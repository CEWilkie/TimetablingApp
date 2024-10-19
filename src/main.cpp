#include <QApplication>
#include <QFile>

#include "GraphicalUI/StudentHomeWindow.h"
#include "GraphicalUI/LoginWindow.h"
#include "GraphicalUI/WindowStack.h"

#include "UserAccounts/AccountManager.h"

int main(int argc, char** argv) {
    QApplication application(argc, argv);

    // Open and apply the stylesheet to the Qt Widgets
    QFile stylesheet("../src/graphicalUI/stylesheet.css");
    if (stylesheet.open(QIODevice::ReadOnly)) {
        QTextStream styleStream(&stylesheet);
        QString stylesheetString = styleStream.readAll();
        application.setStyleSheet(stylesheetString);
    } else {
        printf("failed to open css stylesheet.\n");
    }

    // Initialise the windows
    windowStack->AddWindow(WINDOWID::LOGIN, new LoginWindow());
    windowStack->AddWindow(WINDOWID::STUDENTHOME, new StudentHomeWindow());

    // Set and show the log-in page
    windowStack->SwitchWindow(WINDOWID::LOGIN);

    return QApplication::exec();
}