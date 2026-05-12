#ifndef STARTSCENE_H
#define STARTSCENE_H

#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QGraphicsRectItem>
#include <QGraphicsSceneMouseEvent>

class StartScene : public QGraphicsScene
{
    Q_OBJECT
public:
    explicit StartScene(QObject *parent = nullptr);

signals:
    void startGameClicked(); // 点击开始，通知主窗口

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

private:
    QGraphicsRectItem *m_startBtn;
    QGraphicsTextItem *m_startText;
    QGraphicsTextItem *m_title;
};

#endif // STARTSCENE_H
