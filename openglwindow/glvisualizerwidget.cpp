#include "glvisualizerwidget.h"

#include "bigbangscene.h"

#include "particle_render.h"

#include <QDebug>

#include <QShowEvent>



GlVisualizerWidget::GlVisualizerWidget(QWidget* parent)

    : QOpenGLWidget(parent)

    , scene(nullptr)

    , prender(nullptr)

    , frameTimer(new QTimer(this))

    , glReady(false)

{

    setMinimumSize(600, 400);

    QSurfaceFormat fmt;

    fmt.setDepthBufferSize(24);

    fmt.setSamples(4);

    fmt.setProfile(QSurfaceFormat::CompatibilityProfile);

    fmt.setVersion(2, 1);

    setFormat(fmt);



    connect(frameTimer, SIGNAL(timeout()), this, SLOT(update()));
    frameTimer->start(33);

}



GlVisualizerWidget::~GlVisualizerWidget()

{

    makeCurrent();

    delete scene;

    delete prender;

    doneCurrent();

}



void GlVisualizerWidget::showEvent(QShowEvent* event)

{

    QOpenGLWidget::showEvent(event);

    update();

}



void GlVisualizerWidget::initializeGL()

{

    initializeOpenGLFunctions();

    glClearColor(0.04f, 0.05f, 0.1f, 1.f);



    prender = new ParticleRender();

    prender->init(this, false);

    const int w = qMax(600, width());

    const int h = qMax(400, height());

    scene = new BigBangScene(this, w, h);

    scene->prender = prender;

    scene->init();

    glReady = true;

    qDebug() << "GlVisualizerWidget initialized" << w << h;

}



void GlVisualizerWidget::paintGL()

{

    if (!glReady || !scene)

        return;

    scene->render();

}



void GlVisualizerWidget::resizeGL(int w, int h)
{
    if (scene)
        scene->setViewportSize(qMax(1, w), qMax(1, h));
}



void GlVisualizerWidget::notePlaySlot(std::vector<Notestruct>* song, Notestruct note)

{

    if (scene)

        scene->NotePlaySlot(song, note);

    update();

}

