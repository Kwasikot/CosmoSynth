#ifndef QTAUDIODRIVER_H
#define QTAUDIODRIVER_H

#include "buffer.h"
#include <QObject>
#include <QThread>
#include <QMutex>
#include <QWaitCondition>
#include <QAudioOutput>
#include <atomic>
#include <vector>

class QtAudioDriver : public QThread
{
    Q_OBJECT
public:
    static QtAudioDriver* sharedInstance();

    QtAudioDriver();
    explicit QtAudioDriver(QtAudioDriver* parentDriver);

    int open();
    int out_pcm(short* buf, unsigned long len);
    void out_buffer(Buffer* buf);
    void stopPlayback();
    int close();
    int drop_pcm_frames();

    void run() override;

    bool isReady() const { return ready.load(); }
    int sampleRate() const { return outputSampleRate; }

public slots:
    void qtStateChanged(QAudio::State state);

private:
    void createWorker();
    void playBuffer(Buffer* buf);
    void playBufferOneShot(Buffer* buf);
    void playBufferStreaming(Buffer* buf);

    std::vector<QtAudioDriver*> workers;
    QtAudioDriver* parent;
    QAudioOutput* _ao;
    int outputSampleRate;
    Buffer* currentStreamingBuf;

    std::vector<Buffer*> queue;
    QWaitCondition waitCondition;
    QMutex mutex;
    std::atomic<bool> ready;
    std::atomic<bool> abortPlayback;
    bool bExitThread;
};

#endif
