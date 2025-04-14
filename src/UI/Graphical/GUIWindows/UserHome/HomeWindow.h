//
// Created by cew05 on 08/04/2025.
//

#ifndef TIMETABLINGAPP_HOMEWINDOW_H
#define TIMETABLINGAPP_HOMEWINDOW_H

#include "../../Timetable/TimetableWidget.h"
#include "../../GUIBase/BasicWindow.h"

#include <QLabel>

class HomeWindow : public BasicWindow {
    public:
        HomeWindow();
        ~HomeWindow();

        void SetupWindow() override;
        void CleanupWindow() override;

    private:
        void ViewTimetable();

        // Unique Menubar Options
        QAction* viewTimetable = new QAction("&View Timetable", window->menuWidget());

        // Homepage
        QLabel* welcomeLabel = new QLabel("Welcome _!", cwHomepage);

        // Timetable
        TimetableWidget timetable = TimetableWidget(centralWidget);
};


#endif //TIMETABLINGAPP_HOMEWINDOW_H
