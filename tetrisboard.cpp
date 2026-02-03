#include "tetrisboard.h"
#include <QPainter>
#include <QKeyEvent>
#include <QLabel>
#include <QMessageBox>
#include <QTimer>
#include <QPainterPath>

TetrisBoard::TetrisBoard(QWidget *parent)
    : QFrame(parent), isStarted(false), isPausedState(false),
    isWaitingAfterLine(false), nextPieceLabel(nullptr)  // 初始化为nullptr
{
    setFrameStyle(QFrame::Panel | QFrame::Sunken);
    setFocusPolicy(Qt::StrongFocus);
    clearBoard();

    nextPiece.setRandomShape();

    // 设置定时器 - 但不要在这里开始，等游戏开始再开始
    // timer.start(timeoutTime(), this);  // 注释掉这一行
}

QSize TetrisBoard::sizeHint() const
{
    return QSize(BoardWidth * 20 + frameWidth() * 2,
                 BoardHeight * 20 + frameWidth() * 2);
}

QSize TetrisBoard::minimumSizeHint() const
{
    return QSize(BoardWidth * 5 + frameWidth() * 2,
                 BoardHeight * 5 + frameWidth() * 2);
}

void TetrisBoard::start()
{
    if (isPausedState)
        return;

    isStarted = true;
    isWaitingAfterLine = false;
    numLinesRemoved = 0;
    numPiecesDropped = 0;
    score = 0;
    level = 1;
    clearBoard();

    emit scoreChanged(score);
    emit levelChanged(level);
    emit linesRemoved(numLinesRemoved);

    // 初始化下一个方块
    nextPiece.setRandomShape();
    showNextPiece();  // 显示初始的下一个方块

    newPiece();  // 开始第一个方块

    timer.start(timeoutTime(), this);
}

void TetrisBoard::pause()
{
    if (!isStarted)
        return;

    isPausedState = !isPausedState;
    if (isPausedState) {
        timer.stop();
    } else {
        timer.start(timeoutTime(), this);
    }
    update();
}

void TetrisBoard::resume()
{
    if (!isStarted || !isPausedState)
        return;

    isPausedState = false;
    timer.start(timeoutTime(), this);
    update();
}

void TetrisBoard::clearBoard()
{
    for (int i = 0; i < BoardHeight * BoardWidth; ++i)
        board[i] = NoShape;
}

void TetrisBoard::paintEvent(QPaintEvent *event)
{
    QFrame::paintEvent(event);

    QPainter painter(this);
    QRect rect = contentsRect();

    if (isPausedState) {
        painter.drawText(rect, Qt::AlignCenter, tr("游戏暂停"));
        return;
    }

    int boardTop = rect.bottom() - BoardHeight * squareHeight();

    // 绘制已落下的方块
    for (int i = 0; i < BoardHeight; ++i) {
        for (int j = 0; j < BoardWidth; ++j) {
            TetrisShape shape = shapeAt(j, BoardHeight - i - 1);
            if (shape != NoShape)
                drawSquare(painter, rect.left() + j * squareWidth(),
                           boardTop + i * squareHeight(), shape);
        }
    }

    // 绘制当前下落的方块
    if (curPiece.shape() != NoShape) {
        for (int i = 0; i < 4; ++i) {
            int x = curX + curPiece.x(i);
            int y = curY - curPiece.y(i);
            drawSquare(painter, rect.left() + x * squareWidth(),
                       boardTop + (BoardHeight - y - 1) * squareHeight(),
                       curPiece.shape());
        }
    }
}

void TetrisBoard::keyPressEvent(QKeyEvent *event)
{
    if (!isStarted || isPausedState || curPiece.shape() == NoShape) {
        QFrame::keyPressEvent(event);
        return;
    }

    switch (event->key()) {
    case Qt::Key_Left:
        tryMove(curPiece, curX - 1, curY);
        break;
    case Qt::Key_Right:
        tryMove(curPiece, curX + 1, curY);
        break;
    case Qt::Key_Down:
        tryMove(curPiece.rotatedRight(), curX, curY);
        break;
    case Qt::Key_Up:
        tryMove(curPiece.rotatedLeft(), curX, curY);
        break;
    case Qt::Key_Space:
        dropDown();
        break;
    case Qt::Key_D:
        oneLineDown();
        break;
    default:
        QFrame::keyPressEvent(event);
    }
}

void TetrisBoard::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == timer.timerId()) {
        if (isWaitingAfterLine) {
            isWaitingAfterLine = false;
            newPiece();
            timer.start(timeoutTime(), this);
        } else {
            oneLineDown();
        }
    } else {
        QFrame::timerEvent(event);
    }
}

void TetrisBoard::dropDown()
{
    int dropHeight = 0;
    int newY = curY;
    while (newY > 0) {
        if (!tryMove(curPiece, curX, newY - 1))
            break;
        --newY;
        ++dropHeight;
    }
    pieceDropped(dropHeight);
}

void TetrisBoard::oneLineDown()
{
    if (!tryMove(curPiece, curX, curY - 1))
        pieceDropped(0);
}

void TetrisBoard::pieceDropped(int dropHeight)
{
    for (int i = 0; i < 4; ++i) {
        int x = curX + curPiece.x(i);
        int y = curY - curPiece.y(i);
        shapeAt(x, y) = curPiece.shape();
    }

    ++numPiecesDropped;
    if (numPiecesDropped % 25 == 0) {
        ++level;
        timer.start(timeoutTime(), this);
        emit levelChanged(level);
    }

    score += dropHeight + 7;
    emit scoreChanged(score);

    removeFullLines();
    if (!isWaitingAfterLine)
        newPiece();
}

void TetrisBoard::removeFullLines()
{
    int numFullLines = 0;

    for (int i = BoardHeight - 1; i >= 0; --i) {
        bool lineIsFull = true;

        for (int j = 0; j < BoardWidth; ++j) {
            if (shapeAt(j, i) == NoShape) {
                lineIsFull = false;
                break;
            }
        }

        if (lineIsFull) {
            ++numFullLines;
            for (int k = i; k < BoardHeight - 1; ++k) {
                for (int j = 0; j < BoardWidth; ++j)
                    shapeAt(j, k) = shapeAt(j, k + 1);
            }
            for (int j = 0; j < BoardWidth; ++j)
                shapeAt(j, BoardHeight - 1) = NoShape;
        }
    }

    if (numFullLines > 0) {
        numLinesRemoved += numFullLines;
        score += 100 * numFullLines * numFullLines;
        emit linesRemoved(numLinesRemoved);
        emit scoreChanged(score);

        isWaitingAfterLine = true;
        curPiece.setShape(NoShape);
        update();
    }
}

void TetrisBoard::newPiece()
{
    curPiece = nextPiece;
    nextPiece.setRandomShape();

    // 显示下一个方块
    showNextPiece();

    curX = BoardWidth / 2 - 1;
    curY = BoardHeight - 2 + curPiece.minY();

    if (!tryMove(curPiece, curX, curY)) {
        curPiece.setShape(NoShape);
        timer.stop();
        isStarted = false;

        QMessageBox::information(this, tr("游戏结束"),
                                 tr("游戏结束!\n你的得分: %1").arg(score));
    }

    update();  // 更新游戏板显示
}

void TetrisBoard::setNextPieceLabel(QLabel *label) {
    nextPieceLabel = label;
    showNextPiece(); // 立即显示一次
}

void TetrisBoard::showNextPiece()
{
    // 检查标签是否存在
    if (!nextPieceLabel) {
        return;
    }

    // 创建预览图像
    QPixmap pixmap(100, 100);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    // 绘制背景
    painter.fillRect(0, 0, 100, 100, QColor(240, 240, 240));

    // 绘制网格
    painter.setPen(QPen(QColor(200, 200, 200), 1));
    for (int i = 0; i <= 4; i++) {
        painter.drawLine(i * 25, 0, i * 25, 100);
        painter.drawLine(0, i * 25, 100, i * 25);
    }

    // 获取方块形状
    TetrisShape shape = nextPiece.shape();

    if (shape != NoShape) {
        // 计算方块位置（居中显示）
        int minX = nextPiece.minX();
        int maxX = nextPiece.maxX();
        int minY = nextPiece.minY();
        int maxY = nextPiece.maxY();

        int width = maxX - minX + 1;
        int height = maxY - minY + 1;

        // 计算偏移量使方块居中
        int offsetX = (4 - width) * 25 / 2;
        int offsetY = (4 - height) * 25 / 2;

        // 绘制方块
        for (int i = 0; i < 4; i++) {
            int x = nextPiece.x(i) - minX;
            int y = nextPiece.y(i) - minY;

            // 计算绘制位置
            int drawX = offsetX + x * 25;
            int drawY = offsetY + (height - 1 - y) * 25;  // 反转Y轴

            // 绘制方块
            static const QColor colorTable[8] = {
                QColor(0, 0, 0, 0),     // NoShape (透明)
                QColor(255, 0, 0),      // ZShape
                QColor(0, 255, 0),      // SShape
                QColor(0, 0, 255),      // LineShape
                QColor(255, 255, 0),    // TShape
                QColor(255, 0, 255),    // SquareShape
                QColor(0, 255, 255),    // LShape
                QColor(255, 165, 0)     // MirroredLShape
            };

            QColor color = colorTable[int(shape)];

            // 绘制方块主体
            painter.fillRect(drawX + 1, drawY + 1, 23, 23, color);

            // 绘制高光效果
            painter.setPen(color.lighter(150));
            painter.drawLine(drawX, drawY + 24, drawX, drawY);
            painter.drawLine(drawX, drawY, drawX + 24, drawY);

            // 绘制阴影效果
            painter.setPen(color.darker(150));
            painter.drawLine(drawX + 1, drawY + 24, drawX + 24, drawY + 24);
            painter.drawLine(drawX + 24, drawY + 1, drawX + 24, drawY + 24);
        }
    }

    painter.end();

    // 设置到标签
    nextPieceLabel->setPixmap(pixmap);
}

bool TetrisBoard::tryMove(const TetrisPiece &newPiece, int newX, int newY)
{
    for (int i = 0; i < 4; ++i) {
        int x = newX + newPiece.x(i);
        int y = newY - newPiece.y(i);
        if (x < 0 || x >= BoardWidth || y < 0 || y >= BoardHeight)
            return false;
        if (shapeAt(x, y) != NoShape)
            return false;
    }

    curPiece = newPiece;
    curX = newX;
    curY = newY;
    update();
    return true;
}

void TetrisBoard::drawSquare(QPainter &painter, int x, int y, TetrisShape shape)
{
    static const QColor colorTable[8] = {
        QColor(0, 0, 0),       // NoShape
        QColor(255, 0, 0),     // ZShape
        QColor(0, 255, 0),     // SShape
        QColor(0, 0, 255),     // LineShape
        QColor(255, 255, 0),   // TShape
        QColor(255, 0, 255),   // SquareShape
        QColor(0, 255, 255),   // LShape
        QColor(255, 165, 0)    // MirroredLShape
    };

    QColor color = colorTable[int(shape)];
    painter.fillRect(x + 1, y + 1, squareWidth() - 2, squareHeight() - 2, color);

    painter.setPen(color.lighter());
    painter.drawLine(x, y + squareHeight() - 1, x, y);
    painter.drawLine(x, y, x + squareWidth() - 1, y);

    painter.setPen(color.darker());
    painter.drawLine(x + 1, y + squareHeight() - 1,
                     x + squareWidth() - 1, y + squareHeight() - 1);
    painter.drawLine(x + squareWidth() - 1, y + squareHeight() - 1,
                     x + squareWidth() - 1, y + 1);
}
