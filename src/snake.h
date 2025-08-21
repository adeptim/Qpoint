#pragma one

#include <QKeyEvent>
#include <QList>
#include <QTWidgets>

  class Snake : public QWidget {
    protected:
     static const   int el_size_=10;
     static const int DELAY = 140;

     bool inGame;
     bool leftDirection;
     bool rightDirection;
     bool upDirection;
     bool downDirection;
     int timerId;

     void move();

      protected:

       static const    int w_width_= 400;
       static const    int w_height_= 400;

       void keyPressEvent(QKeyEvent *event);
       void timerEvent(QTimerEvent *);
       void paintEvent(QPaintEvent *event);

       void setDirection(Qt::Key d);
  public:
    Snake(QWidget *parent = 0);

    Qt::Key direction_; 
    bool changeDirection_ = true; 

   int dote=3;
   int apple_x;
   int  apple_y;

   QList<QPoint> body ={QPoint(70, 50),QPoint(60, 50),QPoint(50, 50)};
   QPoint head;
   void checkApple();
   void  locateSnake();
   void locateApple(); 
   void initGame() ;
   void  doPainting();
   void checkCollision();
   void gameOver(QPainter &);
  void  restartGame();
};


