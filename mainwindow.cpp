#include <QFileDialog>
#include <QDir>
#include <QtConcurrentRun>
#include <QFutureWatcher>
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "test.h"
#include "ploter.h"
#include "formantsyntform.h"
#include "sounddriverdialog.h"
#include "formantsynthsvg.h"
#include "channelsdlg.h"
#include "FM/fm_dialog.h"
#include "synttestform.h"
#include "openglwindow/glvisualizerwidget.h"
#include "happybirsday.h"
#include "qtaudiodriver.h"
#include "ui_nessyntform.h"
#include "ui_fm_dialog.h"
#include <QKeyEvent>
#include <QSurfaceFormat>

Ploter* p;
Ploter* p2;
Happybirsday* hb_song=0;
FM_Dialog* fwidget3;
//double* wavread(const std::string &filename, WAVEFORMATEX *pwfx, int* N);
//double mag(complex_double d);

QString input_file;

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    gl_widget(0),
    synthWatcher(0)
{
    ui->setupUi(this);
    isPlaying = false;

    QtAudioDriver::sharedInstance();

    input_file = "oh-yeah-everything-is-fine.wav";
    connect(ui->actionSound_driver, SIGNAL(triggered(bool)), this, SLOT(on_sound_Settings()));
    connect(ui->actionPlay_happy_birsday, SIGNAL(triggered(bool)), this, SLOT(play_test_song()));
    connect(ui->actionLoadPatch, SIGNAL(triggered(bool)), this, SLOT(on_load_patch()));
    connect(ui->actionSavePatch, SIGNAL(triggered(bool)), this, SLOT(on_save_patch()));
    connect(ui->pushButtonPlayMidi, SIGNAL(clicked()), this, SLOT(on_play_midi_clicked()));
    connect(ui->pushButtonStopMidi, SIGNAL(clicked()), this, SLOT(on_stop_midi_clicked()));
    connect(ui->pushButtonBrowseMidi, SIGNAL(clicked()), this, SLOT(on_browse_midi_clicked()));
    reloadMidiFileList();


    FormantSyntForm* fwidget = new FormantSyntForm(this);
    active_synth = &fwidget->synt;
    active_synth->bEnabled = true;
    ui->tabWidget->insertTab(0,fwidget,QIcon(),"Formant Synt");
    connect(this, SIGNAL(keyPressSig(int)), &fwidget->synt, SLOT(on_key_press(int)));
    connect(this, SIGNAL(keyReleaseSig(int)), &fwidget->synt, SLOT(on_key_release(int)));
    connect(this, SIGNAL(keyPressSig(int)), ui->pianoWidget, SLOT(on_key_press(int)));
    connect(this, SIGNAL(keyReleaseSig(int)), ui->pianoWidget, SLOT(on_key_release(int)));
    connect(ui->pianoWidget, SIGNAL(sigMouseKeyDown(int)), &fwidget->synt, SLOT(on_key_press(int)));
    connect(ui->pianoWidget, SIGNAL(sigMouseKeyRelease(int)), &fwidget->synt, SLOT(on_key_release(int)));

    //график waveform
    p = new Ploter(0);

    SyntTestForm* nwidget = new SyntTestForm(this);
    ui->tabWidget->insertTab(1,nwidget,QIcon(),"Synt Test");
    connect(this, SIGNAL(keyPressSig(int)), nwidget->synt, SLOT(on_key_press(int)));
    connect(this, SIGNAL(keyReleaseSig(int)), nwidget->synt, SLOT(on_key_release(int)));
    connect(ui->pianoWidget, SIGNAL(sigMouseKeyDown(int)),  nwidget->synt, SLOT(on_key_press(int)));
    connect(ui->pianoWidget, SIGNAL(sigMouseKeyRelease(int)), nwidget->synt, SLOT(on_key_release(int)));

    p->plot->setParent(nwidget->ui->plotFrame);
    p->plot->setGeometry(nwidget->ui->plotFrame->rect());
    p->plot->show();
    p->setZoomer();


    FormantSynthSvg* fwidget2 = new FormantSynthSvg(this);
    ui->tabWidget->insertTab(2,fwidget2,QIcon(),"Formant Synth SVG");
    connect(fwidget2, SIGNAL(sigA_but()), fwidget, SLOT(on_Abutton_clicked()));
    connect(fwidget2, SIGNAL(sigE_but()), fwidget, SLOT(on_Ebutton_clicked()));
    connect(fwidget2, SIGNAL(sigI_but()), fwidget, SLOT(on_Ibutton_clicked()));
    connect(fwidget2, SIGNAL(sigO_but()), fwidget, SLOT(on_Obutton_clicked()));
    connect(this, SIGNAL(keyPressSig(int)), fwidget2, SLOT(on_key_press(int)));
    connect(this, SIGNAL(keyReleaseSig(int)), fwidget2, SLOT(on_key_release(int)));
    connect(ui->pianoWidget, SIGNAL(sigMouseKeyRelease(int)), fwidget2, SLOT(on_key_release(int)));

    fwidget3 = new FM_Dialog(this);
    ui->tabWidget->insertTab(3,fwidget3,QIcon(),"FM");
    connect(this, SIGNAL(keyPressSig(int)), fwidget3->synt, SLOT(on_key_press(int)));
    connect(this, SIGNAL(keyReleaseSig(int)), fwidget3->synt, SLOT(on_key_release(int)));
    connect(ui->pianoWidget, SIGNAL(sigMouseKeyDown(int)),  fwidget3->synt, SLOT(on_key_press(int)));
    connect(ui->pianoWidget, SIGNAL(sigMouseKeyRelease(int)), fwidget3->synt, SLOT(on_key_release(int)));

    gl_widget = new GlVisualizerWidget(this);
    ui->tabWidget->insertTab(4, gl_widget, QIcon(), "OpenGL");
    connect(ui->tabWidget, SIGNAL(currentChanged(int)), gl_widget, SLOT(update()));

    Test test;

}

void MainWindow::print(const QString& str )
{

}

void MainWindow::on_save_patch()
{
    QString fileName = QFileDialog::getSaveFileName(this,
          tr("Save patch"), "./patches/", tr("Patch Files (*.patch)"));
    if(!fileName.contains("patch"))
        fileName+=".patch";
    fwidget3->synt->SavePatch(fileName);

}

void MainWindow::on_load_patch()
{
    QString fileName = QFileDialog::getOpenFileName(this,
          tr("Open patch"), "./patches/", tr("Patch Files (*.patch)"));
    fwidget3->synt->LoadPatch(fileName,0);
    fwidget3->synt->SetCurrentPatch(0);
    fwidget3->AssignToGUI();
}


MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_sound_Settings()
{
    SoundDriverDialog* dialog = new SoundDriverDialog(this);
    dialog->show();
}

void MainWindow::reloadMidiFileList()
{
    const QString current = ui->comboBoxMidiFile->currentText();
    ui->comboBoxMidiFile->clear();
    QDir dir("./midi_data");
    const QStringList files = dir.entryList(QStringList() << "*.txt", QDir::Files, QDir::Name);
    for (const QString& file : files) {
        if (file == "midinote2freq.txt")
            continue;
        ui->comboBoxMidiFile->addItem(file);
    }
    const int index = ui->comboBoxMidiFile->findText(current);
    if (index >= 0)
        ui->comboBoxMidiFile->setCurrentIndex(index);
    else if (ui->comboBoxMidiFile->findText("happy_birsday.txt") >= 0)
        ui->comboBoxMidiFile->setCurrentText("happy_birsday.txt");
}

QString MainWindow::selectedMidiFilePath() const
{
    const QString name = ui->comboBoxMidiFile->currentText();
    if (name.isEmpty())
        return QString();
    return QDir("./midi_data").filePath(name);
}

void MainWindow::startMidiPlayback(const QString& fileName)
{
    if (fileName.isEmpty())
        return;

    if (isPlaying)
        on_stop_midi_clicked();

    if (synthWatcher) {
        synthWatcher->disconnect();
        synthWatcher->deleteLater();
        synthWatcher = 0;
    }

    ChannelsDlg* channels_dlg = new ChannelsDlg(this);
    if (!channels_dlg->exec()) {
        delete channels_dlg;
        return;
    }

    FMSynth* synt = new FMSynth();
    synt->bEnabled = true;
    synt->LoadPatch("./patches/" + channels_dlg->getPatch(0), 0);
    synt->LoadPatch("./patches/" + channels_dlg->getPatch(1), 1);
    synt->LoadPatch("./patches/" + channels_dlg->getPatch(9), 9);
    synt->SetEnabledChannels(channels_dlg->getEnabledChannels());
    delete channels_dlg;

    hb_song = new Happybirsday();
    hb_song->set_synth(synt);
    connect(hb_song, SIGNAL(noteShow(QString)), ui->pianoWidget, SLOT(on_key_show(QString)));
    connect(hb_song, SIGNAL(noteHide(QString)), ui->pianoWidget, SLOT(on_key_hide(QString)));
    if (gl_widget)
        connect(hb_song, &Happybirsday::notePlay, gl_widget, &GlVisualizerWidget::notePlaySlot);

    std::vector<Notestruct>* notes = new std::vector<Notestruct>();
    *notes = hb_song->parse_hb_notes(fileName);
    if (notes->empty()) {
        delete notes;
        delete hb_song;
        hb_song = 0;
        return;
    }

    ui->statusBar->showMessage(tr("Playing %1").arg(QFileInfo(fileName).fileName()));
    isPlaying = true;
    ui->tabWidget->setCurrentIndex(4);

    hb_song->Play(notes, 0);
    if (gl_widget && !notes->empty())
        gl_widget->notePlaySlot(notes, (*notes)[0]);

    synthWatcher = new QFutureWatcher<void>(this);
    connect(synthWatcher, &QFutureWatcher<void>::finished, this, [this]() {
        synthWatcher->deleteLater();
        synthWatcher = 0;
    });

    Happybirsday* songObj = hb_song;
    synthWatcher->setFuture(QtConcurrent::run([songObj]() {
        if (songObj->song)
            songObj->generate_play_wave(*songObj->song);
    }));
}

void MainWindow::playMidiTxtFile(const QString& fileName)
{
    const QFileInfo info(fileName);
    const int index = ui->comboBoxMidiFile->findText(info.fileName());
    if (index >= 0)
        ui->comboBoxMidiFile->setCurrentIndex(index);
    startMidiPlayback(fileName);
}

void MainWindow::on_play_midi_clicked()
{
    startMidiPlayback(selectedMidiFilePath());
}

void MainWindow::on_stop_midi_clicked()
{
    if (synthWatcher) {
        synthWatcher->disconnect();
        synthWatcher->deleteLater();
        synthWatcher = 0;
    }
    if (!isPlaying && !hb_song)
        return;
    if (hb_song) {
        hb_song->Stop();
        delete hb_song;
        hb_song = 0;
    }
    isPlaying = false;
    ui->statusBar->clearMessage();
}

void MainWindow::on_browse_midi_clicked()
{
    const QString fileName = QFileDialog::getOpenFileName(this,
        tr("Open txt"), "./midi_data/", tr("Midi Files (*.txt)"));
    if (fileName.isEmpty())
        return;
    const QString baseName = QFileInfo(fileName).fileName();
    if (ui->comboBoxMidiFile->findText(baseName) < 0)
        ui->comboBoxMidiFile->addItem(baseName);
    ui->comboBoxMidiFile->setCurrentText(baseName);
    startMidiPlayback(fileName);
}

void MainWindow::play_test_song()
{
    if (!isPlaying)
        on_browse_midi_clicked();
    else
        on_stop_midi_clicked();
}

/*
void MainWindow::on_genButton_clicked()
{
    Test test;
    //test.test_gen_voice(ui->f_ot->value(), ui->F1->value(), ui->F2->value(),ui->F3->value(), ui->BW->value(), ui->Ncascade->value());


    complex_double** d;
    int rows, cols;
    d = stft(x, N, 1024, 1024, 1024/4, 8000, &rows, &cols);
    p2->clearvals(0);
    for(int n=0; n < N-5000; n++)
    {
        p->setXY(0,n,x[n]);
        p2->setXY(0,n,y[n]);
    }
    p->update_data();
    p2->update_data();

    //взятие fft
    int f =1024;
    double* fdata = (double*)malloc(sizeof(double)*f*2);
    fdata[0] = 0;
    for(int n=0; n < f; n++)
    {
      fdata[2*n+1] = x[n];
      fdata[2*n+2] = 0;
    }
    four1(fdata,f,1);
    p2->clearvals(0);
    p2->d_curves[0]->setStyle(QwtPlotCurve::Sticks);
    for(int n=0; n < f; n++)
    {
        std::complex<double> d(fdata[2*n+1],fdata[2*n+2]);

        //if(abs(d) > 0.01)
        p2->setXY(0,((double)n/1024)*48000,abs(d));
    }

    p2->update_data();
    QApplication::processEvents();

    //PlaySoundA("mmm-2.wav", 0, SND_FILENAME);

}


void MainWindow::on_pushButton_3_clicked()
{

    std::random_device rd;
    std::mt19937 gen(rd());
    std::normal_distribution<double> d(0.5, 0.15);

    int time = 100;//abs(ui->dateTimeEdit->time().secsTo(QTime(0,0,0)));
    int SampleRate = 44100;
    int Nsamples = floor(time*SampleRate);
    double* x = zeroes(0, floor(time*SampleRate));
    double level=0;
    int pause_length = 3 * SampleRate;
    int next_pause = pause_length;
    p2->clearvals(0);
    p2->set_autoscale(true);

    for(int n=0; n<Nsamples; ++n)
    {
        x[n] = d(gen);
        //qDebug() << x[n];

        if( n >= next_pause && n <= (next_pause + pause_length) )
        {
            x[n] = 0.1 + d(gen)*level;
        }
        if( n == (next_pause + pause_length) )
        {
            pause_length = (3 + rand()%10) * SampleRate;
            next_pause = n + pause_length;
            level = 0.2 * ((double)rand()/RAND_MAX);
        }
        p2->setXY(0,n,x[n]);

    }
    p2->update_data();
    short* data = (short*)malloc(Nsamples*sizeof(short));

    for(int i=0; i<Nsamples; i++)
        data[i] = x[i] * 32768;

    wavwrite("white_noise.wav",data,Nsamples*2,44100,1);

}
    */


void MainWindow::keyPressEvent(QKeyEvent* event)
{
    if( !event->isAutoRepeat() )
      emit keyPressSig(event->key());
}

void MainWindow::keyReleaseEvent(QKeyEvent* event)
{
    if( !event->isAutoRepeat() )
      emit keyReleaseSig(event->key());
}

void MainWindow::on_tabWidget_currentChanged(QWidget *arg1)
{


}

void MainWindow::on_tabWidget_currentChanged(int index)
{
    active_synth->bEnabled = false;
    if(     (ui->tabWidget->currentIndex() == 0) // Formant
         || (ui->tabWidget->currentIndex() == 2) )
    {
        FormantSyntForm* fwidget = (FormantSyntForm*)ui->tabWidget->widget(0);
        active_synth = &fwidget->synt;
        active_synth->bEnabled = true;

    }
    if( ui->tabWidget->currentIndex() == 1) // Nes
    {
        SyntTestForm* fwidget = (SyntTestForm*)ui->tabWidget->widget(index);
        active_synth = fwidget->synt;
        active_synth->bEnabled = true;

    }
    if( ui->tabWidget->currentIndex() == 3) // Nes
    {
        FM_Dialog* fwidget = (FM_Dialog*)ui->tabWidget->widget(index);
        active_synth = fwidget->synt;
        active_synth->bEnabled = true;
        p->plot->setParent(fwidget->ui->plotFrame);
        p->plot->setGeometry(fwidget->ui->plotFrame->rect());
        p->plot->show();

    }

}

void MainWindow::closeEvent(QCloseEvent* event)
{
   Q_UNUSED(event);
   if( hb_song)
   {
       hb_song->Stop();
       delete hb_song;
   }
   if (gl_widget)
       gl_widget->update();
}
