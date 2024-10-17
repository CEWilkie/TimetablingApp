//
// Created by cew05 on 10/10/2024.
//

#ifndef TIMETABLINGAPP_STUDENTHOMEWINDOW_H
#define TIMETABLINGAPP_STUDENTHOMEWINDOW_H

#include <QLabel>
#include <QTableWidget>

#include "BasicWindow.h"
#include "../Timetabling/Timetable.h"
#include "../UserAccounts/Student.h"

class StudentHomeWindow : public BasicWindow {
    private:
        // Unique Menubar Options
        QAction* viewTimetable = new QAction("&View Timetable");

        // Homepage
        QLabel* welcomeLabel = new QLabel("Welcome _!");

        // Timetable
        QWidget* cwTimetable = new QWidget(window);
        QGridLayout* timetableLayout = new QGridLayout(cwTimetable);
        Timetable* timetable = new Timetable(cwTimetable);

    public:
        StudentHomeWindow();
        void SetupWindow() override;
        void CleanupWindow() override;

        void ViewTimetable();

    public slots:

};

#endif //TIMETABLINGAPP_STUDENTHOMEWINDOW_H
