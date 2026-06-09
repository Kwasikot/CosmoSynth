#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFutureWatcher>
#include "syntezer.h"

class GlVisualizerWidget;

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    bool isPlaying;
    explicit MainWindow(QWidget *parent = 0);
    void Play(QString fn="pulse_filt.wav");
    void playMidiTxtFile(const QString& fileName);
    void reloadMidiFileList();
    QString selectedMidiFilePath() const;
    void keyPressEvent(QKeyEvent* event);
    void keyReleaseEvent(QKeyEvent* event);
    void closeEvent(QCloseEvent* event);
    ~MainWindow();
signals:
    void keyPressSig(int);
    void keyReleaseSig(int);
public slots:
    void print(const QString& str );

private slots:
    void on_sound_Settings();
    void on_save_patch();
    void on_load_patch();

    void play_test_song();
    void on_play_midi_clicked();
    void on_stop_midi_clicked();
    void on_browse_midi_clicked();


    void on_tabWidget_currentChanged(QWidget *arg1);

    void on_tabWidget_currentChanged(int index);

private:
    void startMidiPlayback(const QString& fileName);
    Ui::MainWindow *ui;
    Syntezer* active_synth;
    GlVisualizerWidget* gl_widget;
    QFutureWatcher<void>* synthWatcher;

};

#endif // MAINWINDOW_H
