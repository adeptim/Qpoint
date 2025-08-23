#include "snake.h"

#include <QTime>

#include <QtGlobal>
#include <QMessageBox>


Snake::Snake(QWidget *parent) : QWidget(parent)
{

     setStyleSheet("background-color:black;");
     resize(w_width_,w_height_);
     initGame();
     inGame=true;
     direction_ = Qt::Key_Right;
}
void Snake::initGame()
{
        

  locateApple();
  timerId = startTimer(DELAY);
}


void Snake::locateSnake()
{

  QPoint head = body.first();

}
void Snake::locateApple()
{
  apple_x = QRandomGenerator::global()->bounded(1,39)*10;
  apple_y = QRandomGenerator::global()->bounded(1,39)*10;

}
// запуск события рисования
void Snake::paintEvent(QPaintEvent *event)
    {
      Q_UNUSED(event);
      doPainting();
    }
//События на нжатие клавиш
// связано с функцией move
 void Snake::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Up)
     {
        setDirection(Qt::Key_Up);
     }
      if (event->key() == Qt::Key_Down)
       {
         setDirection(Qt::Key_Down);
       }
        if (event->key() == Qt::Key_Left)
          {
            setDirection(Qt::Key_Left);
          }
            if (event->key() == Qt::Key_Right)
             {
              setDirection(Qt::Key_Right);
             }
  }

 
 

void Snake::setDirection(Qt::Key d)
{
    if (!changeDirection_)
     {
      return;
     }

    // Запрещаем движение в противоположную сторону
     if ((direction_ == Qt::Key_Up && d == Qt::Key_Down) ||
         (direction_ == Qt::Key_Down && d == Qt::Key_Up) ||
         (direction_ == Qt::Key_Left && d == Qt::Key_Right) ||
         (direction_ == Qt::Key_Right && d == Qt::Key_Left))
          {
            return;
          }
 direction_ = d;
changeDirection_ = false;
}


void Snake::doPainting()
{
  QPoint head = body.first();
  int x=head.rx();
  int y= head.ry();
  QPainter p(this);
   if (inGame)
    {
      QPen pen;
      QPen pen1;
      pen.setWidth(10);
      pen.setBrush(Qt::red);
      pen1.setWidth(10);
      pen1.setBrush(Qt::green);
      p.setPen(pen);
      p.drawPoint(QPoint(apple_x, apple_y));
      p.drawPoint(QPoint (x,y));
      p.setPen(pen1);
        for(int i=1; i<dote; i++)
          {
            QPoint body_ = body.at(i);
             int z=body_.rx();
             int z1=body_.ry();
             p.drawPoint(QPoint (z,z1));
           }
     }
   else 
    {
      gameOver(p);
     }

}
//запуск таймера игры и начала движения

 void Snake::timerEvent(QTimerEvent *event)
 {
  Q_UNUSED(event);
    if (inGame) {
        checkApple();
        checkCollision();
        move();
    }
//перерисовка окна с заданным промежутком
    repaint();
}

void Snake:: move()
{
  QPoint head1 =  body.first(); // копируем первый сегмент змейки

    // обновляем координаты нового сегмента
    if (direction_ == Qt::Key_Up){
        head1.ry() -= 10; // "head.ry() -= 10" тоже что и head.setY(head.y() - 10), только короче
    }
    if (direction_ == Qt::Key_Down){
        head1.ry() += 10;
    }
    if (direction_ == Qt::Key_Left){
        head1.rx() -= 10;
    }
    if (direction_ == Qt::Key_Right){
        head1.rx() += 10;
    }

  body.prepend(head1);  // добавляет элемент в начало списка
    body.removeLast();   // удаляем последний элемент списка (змейка остается той же длины)

    changeDirection_ = true;
}
;

void Snake::checkApple() {
  QPoint body_ = body.first();

  int z=body_.rx();
  int z1=body_.ry();
    if ((z== apple_x) && (z1 == apple_y))
     {
 dote++;
body.append(body.last());
      
        locateApple();
    }
}


void Snake::checkCollision()
{
 QPoint body_ = body.first();

  int n=body_.rx();
  int m=body_.ry();
 
    if (n >=  w_width_) {
        inGame = false;
    }

    if (n < 0) {
        inGame = false;
    }

    if (m >= w_height_) {
        inGame = false;
    }

    if (m < 0) {
        inGame = false;
    }
     for (int z =1; z< dote-1; z++) {
             
        if (body.at(z)==body.first())
         {
            inGame = false;
        }
    }

    if(!inGame) {
        killTimer(timerId);
    }
}



void Snake::gameOver(QPainter &p) {

  
      QMessageBox msgBox;
msgBox.setText("Game over");
msgBox.setInformativeText("Do you want to restart?");
msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
msgBox.setDefaultButton(QMessageBox::Yes);
int ret = msgBox.exec();
    switch (ret) {
       case QMessageBox::Yes:
          restartGame();  // перезапуск игры
           break;
        case QMessageBox::No:
             QApplication::quit();  // выход из игры
            break;
                    }

}
void Snake::restartGame()
{
body.clear();
dote=3;
  body.append(QPoint(70, 50));
   body.append(QPoint(60, 50));
   body.append(QPoint(50, 50));
    direction_ = Qt::Key_Right;
inGame=true;
   initGame();
 

}
