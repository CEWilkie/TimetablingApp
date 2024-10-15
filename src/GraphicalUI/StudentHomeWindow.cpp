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

void StudentHomeWindow::SetupWindow() {
    QString welcome = "Welcome ";
    if (student != nullptr) welcome += student->GetName() += "!";
    welcomeLabel->setText(welcome);

}

void StudentHomeWindow::CleanupWindow() {

}