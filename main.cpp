#include <QApplication> // для QApplication app(argc, argv);
#include <QWidget> // для GameWindow

#include "src/snake.h"


int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    Snake window;  // создаем окно игры
     window.setWindowTitle("Змейка");
    window.show();

    return QApplication::exec();  // запуск цикла обработки событий
}
