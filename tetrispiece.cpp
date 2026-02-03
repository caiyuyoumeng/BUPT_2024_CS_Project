#include "tetrispiece.h"

void TetrisPiece::setRandomShape()
{
    setShape(TetrisShape(QRandomGenerator::global()->bounded(7) + 1));
}

void TetrisPiece::setShape(TetrisShape shape)
{
    static const int coordsTable[8][4][2] = {
        { {0, 0},   {0, 0},   {0, 0},   {0, 0} }, // NoShape
        { {0, -1},  {0, 0},   {-1, 0},  {-1, 1} }, // ZShape
        { {0, -1},  {0, 0},   {1, 0},   {1, 1} },  // SShape
        { {0, -1},  {0, 0},   {0, 1},   {0, 2} },  // LineShape
        { {-1, 0},  {0, 0},   {1, 0},   {0, 1} },  // TShape
        { {0, 0},   {1, 0},   {0, 1},   {1, 1} },  // SquareShape
        { {-1, -1}, {0, -1},  {0, 0},   {0, 1} },  // LShape
        { {1, -1},  {0, -1},  {0, 0},   {0, 1} }   // MirroredLShape
    };

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 2; ++j)
            coords[i][j] = coordsTable[shape][i][j];
    }
    pieceShape = shape;
}

int TetrisPiece::minX() const
{
    int min = coords[0][0];
    for (int i = 1; i < 4; ++i)
        min = qMin(min, coords[i][0]);
    return min;
}

int TetrisPiece::maxX() const
{
    int max = coords[0][0];
    for (int i = 1; i < 4; ++i)
        max = qMax(max, coords[i][0]);
    return max;
}

int TetrisPiece::minY() const
{
    int min = coords[0][1];
    for (int i = 1; i < 4; ++i)
        min = qMin(min, coords[i][1]);
    return min;
}

int TetrisPiece::maxY() const
{
    int max = coords[0][1];
    for (int i = 1; i < 4; ++i)
        max = qMax(max, coords[i][1]);
    return max;
}

TetrisPiece TetrisPiece::rotatedLeft() const
{
    if (pieceShape == SquareShape)
        return *this;

    TetrisPiece result;
    result.pieceShape = pieceShape;

    for (int i = 0; i < 4; ++i) {
        result.setX(i, y(i));
        result.setY(i, -x(i));
    }

    return result;
}

TetrisPiece TetrisPiece::rotatedRight() const
{
    if (pieceShape == SquareShape)
        return *this;

    TetrisPiece result;
    result.pieceShape = pieceShape;

    for (int i = 0; i < 4; ++i) {
        result.setX(i, -y(i));
        result.setY(i, x(i));
    }

    return result;
}
