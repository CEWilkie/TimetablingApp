//
// Created by cew05 on 10/10/2024.
//

#ifndef TIMETABLINGAPP_STUDENTHOMEWINDOW_H
#define TIMETABLINGAPP_STUDENTHOMEWINDOW_H

#include "../Timetable/TimetableWidget.h"

#include "../GUIBase/BasicWindow.h"

#include <QLabel>

class StudentHomeWindow : public BasicWindow {
    private:
        // Unique Menubar Options
        QAction* viewTimetable = new QAction("&View Timetable", window->menuWidget());

        // Homepage
        QLabel* welcomeLabel = new QLabel("Welcome _!", cwHomepage);

        // Timetable
        TimetableWidget timetable = TimetableWidget(centralWidget);

    public:
        StudentHomeWindow();
        void SetupWindow() override;
        void CleanupWindow() override;

        void ViewTimetable();

    public slots:

};

#endif //TIMETABLINGAPP_STUDENTHOMEWINDOW_H
