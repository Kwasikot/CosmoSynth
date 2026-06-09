#include "trianglewindow.h"
#include "bigbangscene.h"
#include "particle_render.h"

TriangleWindow::TriangleWindow()
    : scene(nullptr)
    , prender(nullptr)
    , glReady(false)
{
}

TriangleWindow::~TriangleWindow()
{
    delete scene;
}

void TriangleWindow::initialize()
{
    if (glReady)
        return;

    prender = new ParticleRender();
    prender->init(this);
    const int w = qMax(600, width());
    const int h = qMax(400, height());
    scene = new BigBangScene(this, w, h);
    scene->prender = prender;
    scene->init();
    glReady = true;
}

void TriangleWindow::render()
{
    if (!glReady || !scene)
        return;
    scene->render();
}

void TriangleWindow::notePlaySlot(std::vector<Notestruct>* song, Notestruct note)
{
    if (scene)
        scene->NotePlaySlot(song, note);
}

void TriangleWindow::initSlot()
{
    if (scene)
        scene->init();
}
