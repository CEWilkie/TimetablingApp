//
// Created by cew05 on 10/10/2024.
//

#include "StudentHomeWindow.h"

StudentHomeWindow::StudentHomeWindow() : BasicWindow() {
    // add widgets into layout positions
    layout->addWidget(welcomeLabel, 0, 0);

    // additional widget setup
    // ...

    // connect widgets to member functions
    // ...
}

void StudentHomeWindow::SetupUserHome(const Student *_student) {
    welcomeLabel->setText((QString)"Welcome " + _student->name.c_str());
}
