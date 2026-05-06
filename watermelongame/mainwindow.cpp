#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "GameScene.h"
#include <QGraphicsView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    GameScene *scene = new GameScene(this);
    QGraphicsView *view = new QGraphicsView(scene, this);

    // 禁用滚动条 + 固定窗口大小
    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setFixedSize(400, 600);

    setCentralWidget(view);
}

MainWindow::~MainWindow()
{
    delete ui;
}



