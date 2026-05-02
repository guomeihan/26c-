#ifndef FRUIT_H
#define FRUIT_H

#include<QGraphicsEllipseItem>
#include<QColor>
#include<QBrush>

enum FruitType{
    FRUIT_GRAPE = 0,
    FRUIT_CHERRY,
水果_橙子,
水果_苹果,
水果_梨,
水果_桃子,
水果_菠萝,
水果_甜瓜,
水果_西瓜
};

类 Fruit : 公共 QGraphicsEllipseItem
{
public:
    Fruit(FruitType type, qreal x, qreal y);
    FruitType getType() const;
private:
    FruitType m_type;
    qreal getRadiusByType(FruitType t);
    QColor getColorByType(FruitType t);
};

#endif // FRUIT_H
