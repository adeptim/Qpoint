
#include "food.h"
#include <QtGlobal>
#include <QRandomGenerator>
#include <QList>
void Food::locateApple()
{
  apple_x = QRandomGenerator::global()->bounded(1,39)*10;
  apple_y = QRandomGenerator::global()->bounded(1,39)*10;

}


