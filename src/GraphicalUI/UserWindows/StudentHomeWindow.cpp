//
// Created by cew05 on 10/10/2024.
//

#include "StudentHomeWindow.h"

StudentHomeWindow::StudentHomeWindow() : BasicWindow() {
    window->menuBar()->addAction(viewTimetable);

    // Update the windows
    centralWidget->addWidget(timetable->GetBaseWidget());

    // Homepage layout
    homepageLayout->addWidget(welcomeLabel, 0, 0);

    // Timetable layout
    timetable->FetchLessons();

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
    if (userAccount != nullptr) welcome += userAccount->GetAccountName() += "!";
    welcomeLabel->setText(welcome);


}



/*
 *
 */

void StudentHomeWindow::CleanupWindow() {
    // revert menubar to default
    userOptions->removeAction(viewTimetable);
    centralWidget->setCurrentWidget(cwHomepage);
}



/*
 * Clear away welcome page and display weekly timetable
 *
 */

void StudentHomeWindow::ViewTimetable() {
    centralWidget->setCurrentWidget(timetable->GetBaseWidget());

    timetable->ResetScroll();
}