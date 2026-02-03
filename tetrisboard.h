#ifndef TETRISBOARD_H
#define TETRISBOARD_H

#include <QWidget>
#include <QBasicTimer>
#include <QFrame>
#include <QPointer>
#include "tetrispiece.h"

class QLabel;

class TetrisBoard : public QFrame
{
    Q_OBJECT

public:
    TetrisBoard(QWidget *parent = nullptr);
    void setNextPieceLabel(QLabel *label);
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;


public slots:
    void start();
    void pause();
    void resume();
    bool isPaused() const { return isPausedState; }

signals:
    void scoreChanged(int score);
    void levelChanged(int level);
    void linesRemoved(int lines);
    void nextPieceChanged(const QPixmap& pixmap);
    void gameOver();

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void timerEvent(QTimerEvent *event) override;

private:
    enum { BoardWidth = 10, BoardHeight = 22 };

    TetrisShape &shapeAt(int x, int y) { return board[(y * BoardWidth) + x]; }
    int timeoutTime() { return 1000 / (1 + level); }
    int squareWidth() { return contentsRect().width() / BoardWidth; }
    int squareHeight() { return contentsRect().height() / BoardHeight; }
    void clearBoard();
    void dropDown();
    void oneLineDown();
    void pieceDropped(int dropHeight);
    void removeFullLines();
    void newPiece();
    void showNextPiece();
    bool tryMove(const TetrisPiece &newPiece, int newX, int newY);
    void drawSquare(QPainter &painter, int x, int y, TetrisShape shape);

    QBasicTimer timer;
    bool isStarted;
    bool isPausedState;
    bool isWaitingAfterLine;
    TetrisPiece curPiece;
    TetrisPiece nextPiece;
    int curX;
    int curY;
    int numLinesRemoved;
    int numPiecesDropped;
    int score;
    int level;
    TetrisShape board[BoardWidth * BoardHeight];
    QPointer<QLabel> nextPieceLabel;
};

#endif // TETRISBOARD_H
