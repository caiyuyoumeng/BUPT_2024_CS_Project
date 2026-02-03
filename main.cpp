#include "tetrisgame.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    TetrisGame game;
    game.show();

    return app.exec();
}
