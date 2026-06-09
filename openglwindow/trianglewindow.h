#ifndef TRIANGLEWINDOW_H
#define TRIANGLEWINDOW_H

#include "openglwindow.h"
#include "happybirsday.h"
#include <QColor>
#include <QPainter>
#include <vector>

class TriangleWindow : public OpenGLWindow
{
    Q_OBJECT
public:
    TriangleWindow();

    void initialize() override;
    void render(QPainter* painter) override;

public slots:
    void notePlaySlot(std::vector<Notestruct>* song, Notestruct note);
    void initSlot();

private:
    QColor m_noteColor;
    float m_rotation;
    int m_lastNote;
};

#endif
