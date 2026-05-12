#include "GameScene.h"
#include <QDebug>
#include <QFont>
#include <QRandomGenerator>
#include <QGraphicsPixmapItem>
#include <QGraphicsLineItem>
#include <QPen>

GameScene::GameScene(QObject *parent) : QGraphicsScene(parent)
{
    setSceneRect(0, 0, 700, 950);

    // 初始化分数
    m_isGameOver = false;
    m_gameOverText = nullptr;
    m_score = 0;

    //初始化设置（存储到系统注册表/配置文件）
    m_settings = new QSettings("WatermelonGame", "HighScore", this);
    loadHighScore(); // 加载本地存储的最高分

    // 分数文字··
    m_scoreText = new QGraphicsTextItem("分数：0");
    m_scoreText->setDefaultTextColor(QColor("#8C336E"));
    m_scoreText->setFont(QFont("微软雅黑", 16, QFont::Bold));
    m_scoreText->setPos(10, 10);
    addItem(m_scoreText);

    // 新增：最高分文字
    m_highScoreText = new QGraphicsTextItem(QString("最高分：%1").arg(m_highScore));
    m_highScoreText->setDefaultTextColor(QColor("#E67E22"));
    m_highScoreText->setFont(QFont("微软雅黑", 16, QFont::Bold));
    m_highScoreText->setPos(350, 10); // 放在分数右侧
    addItem(m_highScoreText);

    //初始化重新开始按钮 先隐藏
    m_restartBtn = new QGraphicsRectItem(280,550,140,50);
    m_restartBtn->setBrush(QColor(80, 180, 255));
    m_restartBtn->setPen(QPen(Qt::white,2));
    addItem(m_restartBtn);

    m_restartText = new QGraphicsTextItem("重新开始");
    m_restartText->setFont(QFont("微软雅黑", 14, QFont::Bold));
    m_restartText->setDefaultTextColor(Qt::white);

     // 让文字自动在按钮里居中
     QRectF btnRect = m_restartBtn->rect();
     QRectF textRect = m_restartText->boundingRect();
     m_restartText->setPos(
         btnRect.x() + (btnRect.width() - textRect.width()) / 2,
         btnRect.y() + (btnRect.height() - textRect.height()) / 2
     );
     addItem(m_restartText);


     m_restartBtn->setVisible(false);
     m_restartText->setVisible(false);

     // 初始化预览功能
     m_nextFruitType = static_cast<FruitType>(QRandomGenerator::global()->bounded(3));
     m_previewItem = nullptr;
     m_previewLabel = nullptr;

     // 预览标签
     m_previewLabel = new QGraphicsTextItem("下一个：");
     m_previewLabel->setDefaultTextColor(QColor("#8C336E"));
     m_previewLabel->setFont(QFont("微软雅黑", 12, QFont::Bold));
     m_previewLabel->setPos(10, 50);
     addItem(m_previewLabel);


     // 添加背景图
     QGraphicsPixmapItem *bg = new QGraphicsPixmapItem;
     QPixmap bgPix = QPixmap(":/picture/beijing.png");
     if (bgPix.isNull()) {
         bgPix = QPixmap("beijing.png");
     }
     QPixmap scaledBg = bgPix.scaled(700, 950, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
     bg->setPixmap(scaledBg);
     bg->setZValue(-100);
     addItem(bg);

    //画游戏失败虚线
    QGraphicsLineItem *line = new QGraphicsLineItem(0, 180, 700, 180);
    QPen pen(QColor(158,71,28), 2);
    pen.setStyle(Qt::DashLine);
    line->setPen(pen);
    addItem(line);

    // 定时器:同时检查碰撞和游戏失败
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &QGraphicsScene::advance);
    connect(timer, &QTimer::timeout, this, &GameScene::checkCollisions);
    connect(timer, &QTimer::timeout, this, &GameScene::checkGameOver);
    timer->start(16);

}


GameScene::~GameScene()
{
    if (m_gameOverText) {
        removeItem(m_gameOverText);
        delete m_gameOverText;
    }
}

// 加分
void GameScene::addScore(int s)
{
    if(m_isGameOver) return;
    m_score += s;
    m_scoreText->setPlainText(QString("分数：%1").arg(m_score));
}

// 加载本地存储的最高分
void GameScene::loadHighScore()
{
    // 从配置中读取，默认值为0
    m_highScore = m_settings->value("highScore", 0).toInt();
}

// 保存最高分到本地
void GameScene::saveHighScore()
{
    m_settings->setValue("highScore", m_highScore);
    m_settings->sync(); // 立即同步到存储
}

// 更新最高分显示文字
void GameScene::updateHighScoreDisplay()
{
    m_highScoreText->setPlainText(QString("最高分：%1").arg(m_highScore));
}

// 重新开始游戏逻辑
void GameScene::restartGame()
{
    //清空所有水果
    QList<QGraphicsItem*> allItems = items();
    for(auto item : allItems)
    {
        Fruit *f = qgraphicsitem_cast<Fruit*>(item);
        if(f)
        {
            removeItem(f);
            delete f;
        }
    }

    //重置游戏状态
    m_isGameOver = false;
    m_score = 0;
    m_scoreText->setPlainText("分数：0");

    //隐藏结束文字和按钮
    if(m_gameOverText)
    {
            removeItem(m_gameOverText);
            delete m_gameOverText;
            m_gameOverText = nullptr;
    }
    m_restartBtn->setVisible(false);
    m_restartText->setVisible(false);
}

void GameScene::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    // 如果游戏结束，判断是不是点了重新开始按钮
    if(m_isGameOver)
    {
        QPointF p = event->scenePos();
        // 在按钮范围内点击 → 重启
        if(p.x() >= 280 && p.x() <= 420 && p.y() >= 550 && p.y() <= 600)
        {
            restartGame();
        }
        return;
    }

    // 获取点击位置
    qreal clickY = event->scenePos().y();
    // 核心限制：只有虚线上方才生成水果
    if (clickY >= 180) {
            return;
    }

    // 限制 X 左右不超出屏幕
    qreal x = qBound(20.0, event->scenePos().x(), 680.0);

    // 使用当前待预览的水果类型生成
    FruitType type = m_nextFruitType;
    Fruit *f = new Fruit(type, x, clickY);
    addItem(f);

    // 生成新的下一个水果类型
    m_nextFruitType = static_cast<FruitType>(QRandomGenerator::global()->bounded(3));

    // 更新预览图片
    if (m_previewItem) {
        QPixmap pix(Fruit::getPreviewPixmapPath(m_nextFruitType));
        if (!pix.isNull()) {
            qreal previewRadius = 17 + m_nextFruitType * 5;
            pix = pix.scaled(previewRadius*2, previewRadius*2,
                            Qt::KeepAspectRatio, Qt::SmoothTransformation);
        }
        m_previewItem->setPixmap(pix);
    }
}

void GameScene::checkCollisions()
{
     if (m_isGameOver) return; // 游戏结束后不处理碰撞

    QList<Fruit*> fruits;
    for (auto item : items()) {
        Fruit *f = qgraphicsitem_cast<Fruit*>(item);
        if (f) fruits << f;
    }

    for (int i = 0; i < fruits.size(); i++) {
        Fruit *a = fruits[i];
        for (int j = i + 1; j < fruits.size(); j++) {
            Fruit *b = fruits[j];

            // 碰撞检测（用圆和圆的距离判断，解决穿模）
            QPointF delta = a->pos() - b->pos();
            qreal distance = sqrt(delta.x()*delta.x() + delta.y()*delta.y());
            qreal minDist = a->getRadius() + b->getRadius();

            if (distance < minDist) {
                //碰撞时的物理分离，解决穿模
                qreal overlap = minDist - distance;
                QPointF dir = delta / distance;
                a->setPos(a->pos() + dir * overlap);
                b->setPos(b->pos() - dir * overlap);

                //传递速度并添加碰撞阻尼，让水果更快稳定
                qreal temp = a->vy + b->vy;
                a->vy = temp * 0.35;
                b->vy = temp * 0.35;

                //相同水果合成，合成位置在两个水果中间，速度取两者平均
                if (a->getType() == b->getType() && a->getType() != WATERMELON) {
                    // 合成加分：等级越高分越多
                    addScore( (a->getType()+1) * 2 );

                    FruitType newType = static_cast<FruitType>(a->getType() + 1);
                    QPointF newPos = (a->pos() + b->pos()) / 2;
                    qreal newVy = (a->vy + b->vy) / 2;

                    removeItem(a); delete a;
                    removeItem(b); delete b;

                    Fruit *newFruit = new Fruit(newType, newPos.x(), newPos.y());
                    newFruit->vy = newVy; // 合成后的水果继承速度，不会悬浮
                    addItem(newFruit);
                    return;
                }
            }
        }
    }
}

void GameScene::checkGameOver()
{
    if (m_isGameOver) return;

    for (auto item : items()) {
            Fruit *f = qgraphicsitem_cast<Fruit*>(item);
            if (!f) continue;

            // 水果顶部在危险区域累计超过30帧（约0.5秒）判定失败
            if (f->m_dangerTime > 30) {
                m_isGameOver = true;


                //对比当前分数和最高分，更新最高分
                if (m_score > m_highScore) {
                    m_highScore = m_score;
                    saveHighScore(); // 保存新的最高分
                    updateHighScoreDisplay(); // 更新显示
                }

                // 显示游戏结束文字
               m_gameOverText = new QGraphicsTextItem("游戏结束");
               m_gameOverText->setDefaultTextColor(Qt::red);
               m_gameOverText->setFont(QFont("微软雅黑", 35, QFont::Bold));
               m_gameOverText->setPos(
                   (700 - m_gameOverText->boundingRect().width())/2, 400);
               addItem(m_gameOverText);

               m_restartBtn->setVisible(true);
               m_restartText->setVisible(true);
               break;
           }
      }
}

void GameScene::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    if (m_isGameOver) return;

    QPointF p = event->scenePos();

    // 限制在虚线上方（y < 180）
    qreal previewY = qMin(p.y(), 180.0);

    // 计算下一个水果的半径
    qreal previewRadius = 35 + m_nextFruitType * 10;

    // 创建或更新预览水果
    if (!m_previewItem) {
        QPixmap pix(Fruit::getPreviewPixmapPath(m_nextFruitType));
        if (!pix.isNull()) {
            pix = pix.scaled(previewRadius*2, previewRadius*2,
                           Qt::KeepAspectRatio, Qt::SmoothTransformation);
        }
        m_previewItem = new QGraphicsPixmapItem(pix);
        m_previewItem->setZValue(100);
        addItem(m_previewItem);
    }
    else {
            // 更新预览图片
            QPixmap pix(Fruit::getPreviewPixmapPath(m_nextFruitType));
            if (!pix.isNull()) {
                pix = pix.scaled(previewRadius*2, previewRadius*2,
                               Qt::KeepAspectRatio, Qt::SmoothTransformation);
            }
            m_previewItem->setPixmap(pix);
        }

    // 更新预览位置：X跟随光标，Y限制在虚线上方
    m_previewItem->setPos(p.x() - previewRadius,previewY - previewRadius);
}
