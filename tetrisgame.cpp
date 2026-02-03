#include "tetrisgame.h"
#include <QMessageBox>

TetrisGame::TetrisGame(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(tr("俄罗斯方块"));
    setFixedSize(600, 500);

    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    mainLayout = new QHBoxLayout(centralWidget);

    createGameArea();
    createSidePanel();

    // 连接信号槽
    connect(board, &TetrisBoard::scoreChanged, this, &TetrisGame::updateScore);
    connect(board, &TetrisBoard::levelChanged, this, &TetrisGame::updateLevel);
    connect(board, &TetrisBoard::linesRemoved, this, &TetrisGame::updateLines);

    connect(startButton, &QPushButton::clicked, this, &TetrisGame::startGame);
    connect(pauseButton, &QPushButton::clicked, this, &TetrisGame::pauseGame);
    connect(quitButton, &QPushButton::clicked, this, &QMainWindow::close);
}

void TetrisGame::createGameArea()
{
    board = new TetrisBoard(this);
    mainLayout->addWidget(board);
}

void TetrisGame::createSidePanel()
{
    sideLayout = new QVBoxLayout();

    // 下一个方块预览区域
    nextPieceLabel = new QLabel(tr("下一个方块:"), this);
    nextPieceLabel->setAlignment(Qt::AlignCenter);
    sideLayout->addWidget(nextPieceLabel);

    // 创建专门用于显示下一个方块的标签
    QLabel *nextPieceDisplay = new QLabel(this);
    nextPieceDisplay->setFixedSize(100, 100);
    nextPieceDisplay->setFrameStyle(QFrame::Box | QFrame::Raised);
    nextPieceDisplay->setAlignment(Qt::AlignCenter);
    nextPieceDisplay->setStyleSheet("background-color: #f0f0f0;");
    sideLayout->addWidget(nextPieceDisplay);


    board->setNextPieceLabel(nextPieceDisplay);
    // 连接下一个方块显示

    // 分数显示
    scoreLabel = new QLabel(tr("分数: 0"), this);
    sideLayout->addWidget(scoreLabel);

    // 等级显示
    levelLabel = new QLabel(tr("等级: 1"), this);
    sideLayout->addWidget(levelLabel);

    // 消除行数显示
    linesLabel = new QLabel(tr("消除行数: 0"), this);
    sideLayout->addWidget(linesLabel);

    sideLayout->addSpacing(20);

    // 控制按钮
    startButton = new QPushButton(tr("开始游戏"), this);
    sideLayout->addWidget(startButton);

    pauseButton = new QPushButton(tr("暂停"), this);
    sideLayout->addWidget(pauseButton);

    quitButton = new QPushButton(tr("退出"), this);
    sideLayout->addWidget(quitButton);

    sideLayout->addStretch();

    mainLayout->addLayout(sideLayout);
}

void TetrisGame::startGame()
{
    board->start();
    startButton->setEnabled(false);
    pauseButton->setText(tr("暂停"));
}

void TetrisGame::pauseGame()
{
    if (board->isPaused()) {
        board->resume();
        pauseButton->setText(tr("暂停"));
    } else {
        board->pause();
        pauseButton->setText(tr("继续"));
    }
}

void TetrisGame::updateScore(int score)
{
    scoreLabel->setText(tr("分数: %1").arg(score));
}

void TetrisGame::updateLevel(int level)
{
    levelLabel->setText(tr("等级: %1").arg(level));
}

void TetrisGame::updateLines(int lines)
{
    linesLabel->setText(tr("消除行数: %1").arg(lines));
}
