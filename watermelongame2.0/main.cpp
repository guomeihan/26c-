#include <QApplication>
#include <QGraphicsView>
#include "GameScene.h"
#include "StartScene.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QGraphicsView view;
    view.setFixedSize(700, 950);

    // 先显示开始界面
    StartScene *startScene = new StartScene;
    view.setScene(startScene);
    view.show();

    // 点击开始 → 切换到游戏界面
    QObject::connect(startScene, &StartScene::startGameClicked, [&]() {
        view.setScene(new GameScene);
    });

    return a.exec();
}
