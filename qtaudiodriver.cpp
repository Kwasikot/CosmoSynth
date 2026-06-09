#include "qtaudiodriver.h"
#include <QDebug>
#include <QAudioDeviceInfo>
#include <QElapsedTimer>

namespace {
const int kStreamChunkFrames = 512;
}

QtAudioDriver* QtAudioDriver::sharedInstance()
{
    static QtAudioDriver* instance = nullptr;
    if (!instance)
        instance = new QtAudioDriver();
    return instance;
}

QtAudioDriver::QtAudioDriver()
    : parent(nullptr)
    , _ao(nullptr)
    , outputSampleRate(48000)
    , currentStreamingBuf(nullptr)
    , ready(false)
    , abortPlayback(false)
    , bExitThread(false)
{
    createWorker();
}

QtAudioDriver::QtAudioDriver(QtAudioDriver* parentDriver)
    : parent(parentDriver)
    , _ao(nullptr)
    , outputSampleRate(48000)
    , currentStreamingBuf(nullptr)
    , ready(false)
    , abortPlayback(false)
    , bExitThread(false)
{
}

void QtAudioDriver::createWorker()
{
    if (parent != nullptr)
        return;

    QtAudioDriver* worker = new QtAudioDriver(this);
    workers.push_back(worker);
    worker->start(QThread::HighPriority);
}

void QtAudioDriver::stopPlayback()
{
    if (workers.empty())
        return;

    QtAudioDriver* worker = workers.front();
    QMutexLocker lock(&worker->mutex);
    worker->abortPlayback = true;
    worker->waitCondition.wakeAll();
}

void QtAudioDriver::out_buffer(Buffer* buf)
{
    if (workers.empty() || !buf)
        return;

    QtAudioDriver* worker = workers.front();
    QMutexLocker lock(&worker->mutex);

    if (buf->bStreaming && worker->currentStreamingBuf == buf)
        return;

    worker->abortPlayback = true;
    while (!worker->queue.empty()) {
        Buffer* queued = worker->queue.back();
        worker->queue.pop_back();
        if (!queued->bStreaming)
            delete queued;
    }

    worker->queue.push_back(buf);
    worker->waitCondition.wakeAll();
}

void QtAudioDriver::playBuffer(Buffer* buf)
{
    if (!buf || !_ao)
        return;

    if (buf->bStreaming)
        playBufferStreaming(buf);
    else
        playBufferOneShot(buf);
}

void QtAudioDriver::playBufferStreaming(Buffer* buf)
{
    abortPlayback = false;
    currentStreamingBuf = buf;

    if (_ao->state() != QAudio::StoppedState)
        _ao->stop();

    QIODevice* io = _ao->start();
    if (!io) {
        qWarning() << "QAudioOutput start failed, error:" << _ao->error();
        currentStreamingBuf = nullptr;
        return;
    }

    const int totalSrcFrames = int(buf->samples.size()) / 2;
    const int bytesPerFrame = int(2 * sizeof(short));
    const qint64 totalOutFrames = (qint64(totalSrcFrames) * outputSampleRate) / 48000;
    int outFrame = 0;

    QElapsedTimer clock;
    clock.start();

    std::vector<short> chunk(size_t(kStreamChunkFrames * 2));

    while (!abortPlayback.load()) {
        const qint64 dueFrame = (clock.elapsed() * outputSampleRate) / 1000;

        while (outFrame < dueFrame && outFrame < totalOutFrames) {
            if (!buf->timeEnd.isNull() && QTime::currentTime() >= buf->timeEnd)
                goto done;

            const int framesLeft = int(qMin<qint64>(kStreamChunkFrames, dueFrame - outFrame));
            const int framesLeftClamped = int(qMin<qint64>(framesLeft, totalOutFrames - outFrame));
            if (framesLeftClamped <= 0)
                break;

            for (int i = 0; i < framesLeftClamped; ++i) {
                const int srcFrame = int((qint64(outFrame + i) * 48000) / outputSampleRate);
                if (srcFrame >= totalSrcFrames) {
                    chunk[size_t(i * 2)] = 0;
                    chunk[size_t(i * 2 + 1)] = 0;
                } else {
                    chunk[size_t(i * 2)] = buf->samples[size_t(srcFrame * 2)];
                    chunk[size_t(i * 2 + 1)] = buf->samples[size_t(srcFrame * 2 + 1)];
                }
            }

            const int chunkBytes = framesLeftClamped * bytesPerFrame;
            const char* data = reinterpret_cast<const char*>(chunk.data());
            int written = 0;
            while (written < chunkBytes) {
                const int w = io->write(data + written, chunkBytes - written);
                if (w > 0) {
                    written += w;
                    continue;
                }
                if (_ao->error() != QAudio::NoError)
                    goto done;
                QThread::msleep(2);
            }

            outFrame += framesLeftClamped;
        }

        if (buf->bWrited && outFrame >= totalOutFrames)
            break;

        QThread::msleep(3);
    }

done:
    _ao->stop();
    currentStreamingBuf = nullptr;
}

void QtAudioDriver::playBufferOneShot(Buffer* buf)
{
    abortPlayback = false;

    if (_ao->state() != QAudio::StoppedState)
        _ao->stop();

    QIODevice* io = _ao->start();
    if (!io) {
        qWarning() << "QAudioOutput start failed, error:" << _ao->error();
        delete buf;
        return;
    }

    const int totalSrcFrames = int(buf->samples.size()) / 2;
    const int bytesPerFrame = int(2 * sizeof(short));
    const int outFrames = (totalSrcFrames * outputSampleRate) / 48000;
    std::vector<short> resampled(size_t(outFrames * 2));

    for (int i = 0; i < outFrames; ++i) {
        const int srcFrame = (i * 48000) / outputSampleRate;
        const int idx = qMin(srcFrame * 2, (totalSrcFrames - 1) * 2);
        resampled[size_t(i * 2)] = buf->samples[size_t(idx)];
        resampled[size_t(i * 2 + 1)] = buf->samples[size_t(idx + 1)];
    }

    const int sampleBytes = int(resampled.size() * sizeof(short));
    const char* data = reinterpret_cast<const char*>(resampled.data());
    int written = 0;
    while (written < sampleBytes) {
        if (abortPlayback.load())
            break;
        const int chunk = io->write(data + written, sampleBytes - written);
        if (chunk > 0) {
            written += chunk;
            continue;
        }
        if (_ao->error() != QAudio::NoError) {
            qWarning() << "QAudioOutput write error:" << _ao->error();
            break;
        }
        QThread::msleep(5);
    }

    const qint64 totalPlayMs = qint64(written) * 1000LL / (outputSampleRate * 4);
    QElapsedTimer elapsed;
    elapsed.start();

    while (!abortPlayback.load()) {
        if (!buf->timeEnd.isNull() && QTime::currentTime() >= buf->timeEnd)
            break;
        if (buf->timeEnd.isNull() && elapsed.elapsed() >= totalPlayMs)
            break;
        QThread::msleep(5);
    }

    _ao->stop();
    delete buf;
}

void QtAudioDriver::run()
{
    if (parent == nullptr)
        return;

    if (!open())
        return;

    forever {
        Buffer* buf = nullptr;
        {
            QMutexLocker lock(&mutex);
            while (queue.empty() && !bExitThread)
                waitCondition.wait(&mutex);
            if (bExitThread)
                return;
            buf = queue.back();
            queue.clear();
        }

        playBuffer(buf);
    }
}

int QtAudioDriver::out_pcm(short*, unsigned long)
{
    return 0;
}

int QtAudioDriver::drop_pcm_frames()
{
    stopPlayback();
    return 0;
}

int QtAudioDriver::close()
{
    bExitThread = true;
    abortPlayback = true;
    waitCondition.wakeAll();
    if (_ao) {
        _ao->stop();
        delete _ao;
        _ao = nullptr;
    }
    ready = false;
    return 0;
}

void QtAudioDriver::qtStateChanged(QAudio::State state)
{
    if (_ao && _ao->error() != QAudio::NoError)
        qWarning() << "QAudioOutput error:" << _ao->error() << "state:" << state;
}

int QtAudioDriver::open()
{
    if (_ao)
        return 1;

    QAudioFormat format;
    format.setSampleRate(48000);
    format.setChannelCount(2);
    format.setSampleSize(16);
    format.setCodec("audio/pcm");
    format.setByteOrder(QAudioFormat::LittleEndian);
    format.setSampleType(QAudioFormat::SignedInt);

    QAudioDeviceInfo deviceInfo = QAudioDeviceInfo::defaultOutputDevice();
    if (!deviceInfo.isFormatSupported(format))
        format = deviceInfo.nearestFormat(format);

    if (!format.isValid() || format.sampleSize() != 16) {
        qWarning() << "No valid 16-bit PCM output format found";
        return 0;
    }

    _ao = new QAudioOutput(deviceInfo, format);
    _ao->setVolume(1.0);
    _ao->setBufferSize(32768);
    outputSampleRate = format.sampleRate();
    connect(_ao, SIGNAL(stateChanged(QAudio::State)), this, SLOT(qtStateChanged(QAudio::State)), Qt::DirectConnection);
    ready = true;
    if (outputSampleRate != 48000)
        qDebug() << "QtAudioDriver streaming resample 48000 ->" << outputSampleRate;
    qDebug() << "QtAudioDriver opened:" << deviceInfo.deviceName()
             << format.sampleRate() << "Hz," << format.channelCount() << "ch";
    return 1;
}
