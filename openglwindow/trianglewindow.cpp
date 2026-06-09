#include "trianglewindow.h"
#include <QPainter>
#include <QPolygonF>
#include <QtMath>

TriangleWindow::TriangleWindow()
    : m_noteColor(80, 160, 255)
    , m_rotation(0.f)
    , m_lastNote(60)
{
}

void TriangleWindow::initialize()
{
    glClearColor(0.08f, 0.09f, 0.14f, 1.f);
}

void TriangleWindow::render(QPainter* painter)
{
    m_rotation += 0.8f;
    if (m_rotation > 360.f)
        m_rotation -= 360.f;

    const int w = width();
    const int h = height();
    painter->fillRect(0, 0, w, h, QColor(20, 23, 36));
    painter->setRenderHint(QPainter::Antialiasing, true);

    const float scale = 0.35f + (m_lastNote - 60) * 0.004f;
    const float cx = w * 0.5f;
    const float cy = h * 0.5f;
    const float size = qMin(w, h) * scale;

    QPolygonF triangle;
    for (int i = 0; i < 3; ++i) {
        const float angle = qDegreesToRadians(m_rotation + i * 120.f);
        triangle << QPointF(cx + size * qCos(angle), cy + size * qSin(angle));
    }

    QLinearGradient grad(triangle[0], triangle[2]);
    grad.setColorAt(0.f, m_noteColor);
    grad.setColorAt(1.f, m_noteColor.darker(160));
    painter->setBrush(grad);
    painter->setPen(QPen(m_noteColor.lighter(120), 2));
    painter->drawPolygon(triangle);

    painter->setPen(Qt::white);
    painter->drawText(12, 24, QString("OpenGL | note %1").arg(m_lastNote));
}

void TriangleWindow::notePlaySlot(std::vector<Notestruct>* song, Notestruct note)
{
    Q_UNUSED(song);
    m_lastNote = note.note;
    const int hue = (static_cast<int>(note.note) * 17) % 360;
    m_noteColor = QColor::fromHsv(hue, 220, 255);
    renderLater();
}

void TriangleWindow::initSlot()
{
    m_rotation = 0.f;
    renderLater();
}
