#include "Fruit.h"

Fruit::Fruit(FruitType type, qreal x, qreal y)
    : m_type(type), vy(0)
{
    m_radius = 15 + type * 10;
    setRect(-m_radius, -m_radius, m_radius*2, m_radius*2);
    setPos(x, y);

    QColor c;
    switch(type) {
    case GRAPE:     c = QColor(128,0,128); break;
    case CHERRY:    c = Qt::red; break;
    case ORANGE:    c = QColor(255,165,0); break;
    case APPLE:     c = Qt::red; break;
    case PEAR:      c = Qt::yellow; break;
    case PEACH:     c = QColor(255,192,203); break;
    case PINEAPPLE: c = QColor(255,215,0); break;
    case MELON:     c = QColor(0,255,0); break;
    case WATERMELON:c = QColor(0,128,0); break;
    default:        c = Qt::white;
    }
    setBrush(QBrush(c));
}

void Fruit::advance(int phase)
{
    if (!phase) return;

    // 重力
    vy += 0.4;
    moveBy(0, vy);

    // 碰到地面反弹
    if (y() + m_radius > 600) {
        setY(600 - m_radius);
        vy = -vy * 0.5; // 反弹衰减
        if (qAbs(vy) < 0.1) vy = 0; // 速度太小就停住
    }
}
