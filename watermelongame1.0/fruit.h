#ifndef FRUIT_H
#define FRUIT_H

#include <QGraphicsEllipseItem>
#include <QColor>
#include <QBrush>
#include <QObject>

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

protected:
    void advance(int phase) override;

private:
    FruitType m_type;
    qreal m_radius;
};

#endif // FRUIT_H
