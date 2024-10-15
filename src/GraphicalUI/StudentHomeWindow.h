//
// Created by cew05 on 10/10/2024.
//

#ifndef TIMETABLINGAPP_STUDENTHOMEWINDOW_H
#define TIMETABLINGAPP_STUDENTHOMEWINDOW_H

#include <QLabel>

#include "BasicWindow.h"
#include "../Student.h"

class StudentHomeWindow : public BasicWindow {
    private:
        // student info
        QLabel* welcomeLabel = new QLabel("Welcome _!");

    public:
        StudentHomeWindow();
        void SetupUserHome(const Student* _student);

    public slots:

};

#endif //TIMETABLINGAPP_STUDENTHOMEWINDOW_H
