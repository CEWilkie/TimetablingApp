#include <QApplication>
#include <QStackedWidget>

#include "GraphicalUI/StudentHomeWindow.h"
#include "GraphicalUI/LoginWindow.h"

int main(int argc, char** argv) {
    QApplication application(argc, argv);

    // Initialise the windows
    windowStack->AddWindow(WINDOWID::LOGIN, LoginWindow());
    windowStack->AddWindow(WINDOWID::STUDENTHOME, StudentHomeWindow());

    // Set and show the log-in page
    windowStack->SwitchWindow(WINDOWID::STUDENTHOME);

    return QApplication::exec();
}