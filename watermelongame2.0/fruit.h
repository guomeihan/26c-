#ifndef FRUIT_H
#define FRUIT_H

#include <QGraphicsEllipseItem>
#include <QColor>
#include <QBrush>
#include <QObject>
#include <QPainter>
#include <QPixmap>

enum FruitType {
    GRAPE = 0,
    CHERRY,
    ORANGE,
    APPLE,
    PEAR,
    PEACH,
    PINEAPPLE,
    MELON,
    WATERMELON
};

class Fruit : public QObject, public QGraphicsEllipseItem
{
    Q_OBJECT
public:
    explicit Fruit(FruitType type, qreal x, qreal y);

    FruitType getType() const { return m_type; }
    qreal vy;       // 垂直速度
    qreal getRadius() const { return m_radius; }

    int m_dangerTime = 0;  // 在危险区域的累计时间

    static QString getPreviewPixmapPath(FruitType type);

protected:
    void advance(int phase) override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    FruitType m_type;
    qreal m_radius;
    QPixmap m_pixmap;


};

#endif // FRUIT_H
