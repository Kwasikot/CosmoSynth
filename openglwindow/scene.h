#ifndef OPENGLWINDOW_SCENE_H
#define OPENGLWINDOW_SCENE_H

#include <QOpenGLFunctions>

class Scene
{
public:
    Scene(QOpenGLFunctions* functions, int width, int height)
        : f(functions)
        , m_width(width)
        , m_height(height)
    {
    }

    virtual ~Scene() {}

    virtual void init() = 0;
    virtual void render() = 0;

    int width() const { return m_width; }
    int height() const { return m_height; }
    void setViewportSize(int w, int h) { m_width = w; m_height = h; }

    int Nframe = 0;
    float t = 0.f;
    float delta_t = 0.f;

protected:
    QOpenGLFunctions* f;
    int m_width;
    int m_height;
};

#endif
