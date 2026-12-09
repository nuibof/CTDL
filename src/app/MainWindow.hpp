#pragma once

#include <QMainWindow>

namespace app {

class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override = default;
};

} // namespace app
