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
    timetableLayout->addWidget(timetableCanvas, 0, 0);
    timetableCanvas->setEditTriggers(QAbstractItemView::NoEditTriggers);
    timetableCanvas->setSelectionMode(QAbstractItemView::NoSelection);

    QStringList headers {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
    timetableCanvas->setHorizontalHeaderLabels(headers);

    headers = {};
    for (int h = 0; h < 24; h++) {
        timetableCanvas->setRowHeight(h, 50);
        std::string timeslotLabel  = std::to_string((h > 12) ? h - 12 : h); // block start time
        timeslotLabel += (h < 12 ? "am -> " : "pm -> ");                        // until
        timeslotLabel += std::to_string((h+1 > 12) ? h+1 - 12 : h+1);       // block end time
        timeslotLabel += ((h+1 < 12 || h+1 == 24) ? "am" : "pm");
        headers.push_back(QString(timeslotLabel.c_str()));
    }
    timetableCanvas->setVerticalHeaderLabels(headers);

    auto* timeslot = new QWidget;
    timeslot->setObjectName("ttSlotBase");
    auto* tsl = new QGridLayout(timeslot);
    auto l1 = new QLabel("Year 2 Group Meeting");
    auto l2 = new QLabel("Peter Blanchfield");
    auto l3 = new QLabel("MAE124");
    auto l4 = new QLabel();
    l1->setWordWrap(true);
    l4->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    tsl->rowStretch(1);
    tsl->addWidget(l1, 0, 0);
    tsl->addWidget(l2, 1, 0);
    tsl->addWidget(l3, 2, 0);
    tsl->addWidget(l4, 3, 0);

    for (int w = 0; w < 4; w++) {
        tsl->itemAt(w)->widget()->setObjectName("ttSlotInfo");
    }

    timetableCanvas->setSpan(7, 0, 5, 1);
    timetableCanvas->setCellWidget(7, 0, timeslot);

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