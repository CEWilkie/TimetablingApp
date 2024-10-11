#include <QApplication>
#include <QStackedWidget>

#include "GraphicalUI/MainWindow.h"
#include "GraphicalUI/LoginWindow.h"

int main(int argc, char** argv) {
    QApplication application(argc, argv);

    // Initialise the windows
    stackedWidget = std::make_unique<QStackedWidget>();
    stackedWidget->resize(500,500);
    mainWindow = new MainWindow();
    logInWindow = new LoginWindow();

    // Set and show the log-in page
    stackedWidget->setCurrentWidget(logInWindow->Window());
    stackedWidget->show();

    return QApplication::exec();
}