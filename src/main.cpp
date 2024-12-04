#include "GraphicalUI/QInclude.h"
#include "GraphicalUI/UserWindows/StudentHomeWindow.h"
#include "GraphicalUI/UserWindows/LoginWindow.h"
#include "GraphicalUI/UserWindows/AdminHome/AdminHomeWindow.h"
#include "GraphicalUI/UserWindows/WindowStack.h"

class Application : public QApplication {
    public:
        Application(int argc, char** argv) : QApplication(argc, argv) {
            // Open and apply the stylesheet to the Qt Widgets
            QFile stylesheet("../src/graphicalUI/stylesheet.css");
            if (stylesheet.open(QIODevice::ReadOnly)) {
                QTextStream styleStream(&stylesheet);
                QString stylesheetString = styleStream.readAll();
                setStyleSheet(stylesheetString);
            } else {
                printf("failed to open css stylesheet.\n");
            }
        }

        ~Application() override {
            // ensures that all window objects are destroyed before the application is destroyed
            // primarily to remove the appearance of any issues with QBasicTimer derived from QComboBox.
            windowStack.reset();
        }
};

int main(int argc, char** argv) {
    Application application(argc, argv);

    // Initialise the windows
    windowStack->AddWindow(WINDOWID::LOGIN, new LoginWindow());
    windowStack->AddWindow(WINDOWID::STUDENTHOME, new StudentHomeWindow());
    windowStack->AddWindow(WINDOWID::ADMINHOME, new AdminHomeWindow());

    // Set and show the log-in page
    windowStack->SwitchWindow(WINDOWID::ADMINHOME);

    return Application::exec();
}