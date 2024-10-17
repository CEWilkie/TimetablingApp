#include <QApplication>
#include <QStackedWidget>

#include "GraphicalUI/StudentHomeWindow.h"
#include "GraphicalUI/LoginWindow.h"
#include "GraphicalUI/WindowStack.h"

#include "UserAccounts/AccountManager.h"




int main(int argc, char** argv) {
    QApplication application(argc, argv);

    // Initialise the windows
    windowStack->AddWindow(WINDOWID::LOGIN, new LoginWindow());
    windowStack->AddWindow(WINDOWID::STUDENTHOME, new StudentHomeWindow());

    // Set and show the log-in page
    windowStack->SwitchWindow(WINDOWID::STUDENTHOME);

    return QApplication::exec();
}