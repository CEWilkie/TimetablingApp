//
// Created by cew05 on 10/10/2024.
//

#include "StudentHomeWindow.h"

StudentHomeWindow::StudentHomeWindow() : BasicWindow() {
    window->menuBar()->addAction(viewTimetable);

    // Update the windows
    centralWidget->addWidget(cwTimetable);

    // Homepage layout
    homepageLayout->addWidget(welcomeLabel, 0, 0);

    // Timetable layout
    timetableLayout->addWidget(timetable->GetWidget(), 0, 0);
    timetable->FetchLessons();
    timetable->DisplayLessons();

    // additional widget setup
    welcomeLabel->setAlignment(Qt::AlignmentFlag::AlignJustify);

    // connect widgets to member functions
    QObject::connect(viewTimetable, &QAction::triggered, [this]{ViewTimetable();});
}



/*
 *
 */

void StudentHomeWindow::SetupWindow() {
    // Set up widgets to user account
    QString welcome = "Welcome ";
    if (userAccount != nullptr) welcome += userAccount->GetName() += "!";
    welcomeLabel->setText(welcome);


}



/*
 *
 */

void StudentHomeWindow::CleanupWindow() {
    // revert menubar to default
    userOptions->removeAction(viewTimetable);
}



/*
 * Clear away welcome page and display weekly timetable
 *
 */

void StudentHomeWindow::ViewTimetable() {
    centralWidget->setCurrentWidget(cwTimetable);
}