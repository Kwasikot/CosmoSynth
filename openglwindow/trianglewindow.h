#ifndef TRIANGLEWINDOW_H
#define TRIANGLEWINDOW_H

#include "openglwindow.h"
#include "happybirsday.h"
#include <vector>

class BigBangScene;
class ParticleRender;

class TriangleWindow : public OpenGLWindow
{
    Q_OBJECT
public:
    TriangleWindow();
    ~TriangleWindow();

    void initialize() override;
    void render() override;

public slots:
    void notePlaySlot(std::vector<Notestruct>* song, Notestruct note);
    void initSlot();

private:
    BigBangScene* scene;
    ParticleRender* prender;
    bool glReady;
};

#endif
