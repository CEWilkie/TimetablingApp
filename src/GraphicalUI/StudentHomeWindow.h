//
// Created by cew05 on 10/10/2024.
//

#ifndef TIMETABLINGAPP_STUDENTHOMEWINDOW_H
#define TIMETABLINGAPP_STUDENTHOMEWINDOW_H

#include <QLabel>

#include "BasicWindow.h"
#include "../UserAccounts/Student.h"

class StudentHomeWindow : public BasicWindow {
    private:
        // student info
        Student* student {};
        QLabel* welcomeLabel = new QLabel("Welcome _!");

    public:
        StudentHomeWindow();
        void SetupWindow() override;
        void CleanupWindow() override;

    public slots:

};

#endif //TIMETABLINGAPP_STUDENTHOMEWINDOW_H
