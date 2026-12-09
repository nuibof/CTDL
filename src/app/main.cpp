#include <QApplication>

#include "MainWindow.hpp"

int main(int argc, char* argv[]) {
    QApplication qapp(argc, argv);

    app::MainWindow window;
    window.show();

    return qapp.exec();
}
