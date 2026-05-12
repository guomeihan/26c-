#include "fruit.h"
#include <QPixmap>

Fruit::Fruit(FruitType type, qreal x, qreal y)
     : vy(0), m_type(type)
{
    m_radius = 35 + type * 10;
    setRect(-m_radius, -m_radius, m_radius*2, m_radius*2);
    setPos(x, y);

    vy = 2.0;

    // 加载水果图片
    switch(type) {
    case GRAPE:     m_pixmap = QPixmap(":/picture/grape.png"); break;
    case CHERRY:    m_pixmap = QPixmap(":/picture/cherry.png"); break;
    case ORANGE:    m_pixmap = QPixmap(":/picture/orange.png"); break;
    case APPLE:     m_pixmap = QPixmap(":/picture/apple.png"); break;
    case PEAR:      m_pixmap = QPixmap(":/picture/pear.png"); break;
    case PEACH:     m_pixmap = QPixmap(":/picture/peach.png"); break;
    case PINEAPPLE: m_pixmap = QPixmap(":/picture/pineapple.png"); break;
    case MELON:     m_pixmap = QPixmap(":/picture/melon.png"); break;
    case WATERMELON:m_pixmap = QPixmap(":/picture/watermelon.png"); break;
    default:        m_pixmap = QPixmap();
    }
    // 缩放到水果大小
    if (!m_pixmap.isNull()) {
        m_pixmap = m_pixmap.scaled(m_radius*2, m_radius*2,
                                   Qt::KeepAspectRatio, Qt::SmoothTransformation);
    }

}

void Fruit::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    if (!m_pixmap.isNull()) {
        // 画水果图片
        painter->drawPixmap(-m_radius, -m_radius, m_pixmap);
    } else {
        // 没有图片则画圆形
        QGraphicsEllipseItem::paint(painter, option, widget);
    }
}

void Fruit::advance(int phase)
{
    if (!phase) return;

    // 重力
    vy += 0.8;
    moveBy(0, vy);

    // 碰到地面反弹
    if (y() + m_radius > 950) {
        setY(950 - m_radius);
        vy = -vy * 0.5; // 反弹衰减
        if (qAbs(vy) < 0.5) vy = 0; // 速度太小就停住
    }
    // 左边界
       if (x() - m_radius < 0) {
           setX(m_radius);
       }
       // 右边界
       if (x() + m_radius > 700) {
           setX(700 - m_radius);
       }

    // 速度阻尼：每帧衰减，让水果更快稳定（放在最后）
    if (qAbs(vy) > 0.5) {
        vy *= 0.95;
    }
    // 危险区域计时
    if (y() - m_radius < 180) {
        m_dangerTime++;
    } else {
        m_dangerTime = 0;
    }
}
QString Fruit::getPreviewPixmapPath(FruitType type)
{
        switch(type) {
        case GRAPE:     return ":/picture/grape.png";
        case CHERRY:    return ":/picture/cherry.png";
        case ORANGE:    return ":/picture/orange.png";
        case APPLE:     return ":/picture/apple.png";
        case PEAR:      return ":/picture/pear.png";
        case PEACH:     return ":/picture/peach.png";
        case PINEAPPLE: return ":/picture/pineapple.png";
        case MELON:     return ":/picture/melon.png";
        case WATERMELON:return ":/picture/watermelon.png";
        default:        return "";
        }
}

