#ifndef GLVISUALIZERWIDGET_H
#define GLVISUALIZERWIDGET_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QTimer>
#include <QShowEvent>
#include "happybirsday.h"
#include <vector>

class BigBangScene;
class ParticleRender;

class GlVisualizerWidget : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT
public:
    explicit GlVisualizerWidget(QWidget* parent = nullptr);
    ~GlVisualizerWidget();

public slots:
    void notePlaySlot(std::vector<Notestruct>* song, Notestruct note);

protected:
    void showEvent(QShowEvent* event) override;
    void initializeGL() override;
    void paintGL() override;
    void resizeGL(int w, int h) override;

private:
    BigBangScene* scene;
    ParticleRender* prender;
    QTimer* frameTimer;
    bool glReady;
};

#endif
