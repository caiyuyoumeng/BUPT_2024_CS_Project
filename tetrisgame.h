#ifndef TETRISGAME_H
#define TETRISGAME_H

#include <QMainWindow>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include "tetrisboard.h"

class TetrisGame : public QMainWindow
{
    Q_OBJECT

public:
    TetrisGame(QWidget *parent = nullptr);

private slots:
    void startGame();
    void pauseGame();
    void updateScore(int score);
    void updateLevel(int level);
    void updateLines(int lines);

private:
    void createGameArea();
    void createSidePanel();

    TetrisBoard *board;
    QLabel *scoreLabel;
    QLabel *levelLabel;
    QLabel *linesLabel;
    QLabel *nextPieceLabel;
    QPushButton *startButton;
    QPushButton *pauseButton;
    QPushButton *quitButton;

    QWidget *centralWidget;
    QHBoxLayout *mainLayout;
    QVBoxLayout *sideLayout;
};

#endif // TETRISGAME_H
