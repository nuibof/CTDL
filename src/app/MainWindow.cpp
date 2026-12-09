#include "MainWindow.hpp"

#include <QLabel>
#include <QString>

#include "core/Core.hpp"

namespace app {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    const core::Info info = core::getInfo();
    setWindowTitle(QString::fromStdString(info.projectName));
    resize(960, 600);

    auto* placeholder = new QLabel(
        QString::fromStdString(info.projectName + " (" + info.cppStandard + ") - Scaffold ready."),
        this
    );
    placeholder->setAlignment(Qt::AlignCenter);
    setCentralWidget(placeholder);
}

} // namespace app
