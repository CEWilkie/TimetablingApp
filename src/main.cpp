#include "GraphicalUI/QInclude.h"
#include "GraphicalUI/UserWindows/StudentHomeWindow.h"
#include "GraphicalUI/UserWindows/LoginWindow.h"
#include "GraphicalUI/UserWindows/AdminHomeWindow.h"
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


    SQLite timetable;

    if (timetable.OpenDatabase("../databases/Timetabling.db", SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("TIMETABLE DB: %s", timetable.GetLatestError().second.c_str());
    }


    std::string command = "create table Lessons ("
                          "moduleGroupID int,"
                          "type text,"
                          "room text,"
                          "tutor text,"
                          "startTime time,"
                          "duration time,"
                          "foreign key(moduleGroupID) references ModuleGroups(moduleGroupID)"
                          ")";


//    if (timetable.ExecuteUnchecked(command) != SQLITE_OK) {
//        printf("TIMETABLE CREATION: %s", timetable.GetLatestError().second.c_str());
//    }


    // Set and show the log-in page
    windowStack->SwitchWindow(WINDOWID::ADMINHOME);

    return Application::exec();
}