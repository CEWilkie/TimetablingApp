//
// Created by cew05 on 17/10/2024.
//

#include "Timetable.h"

#include <iomanip>
#include <iostream>
#include <sstream>

Lesson::Lesson(Module *_module, Group *_group, const std::string &_room, const std::string &_type,
               const std::string &_startDate, const std::string &_startTime, const duration &_duration) {
    module = _module;
    group = _group;
    room = _room;
    type = _type;

    std::string startDateTime = _startDate + "-" + _startTime;
    std::istringstream dateStream(_startDate);
    dateStream >> std::get_time(&startTime, "%Y-%m-%d-%H-%M");

    d = {_duration[0], _duration[1]};

    // Setup UI elements
    timeslotBase->setObjectName("ttSlotBase");
    moduleLabel->setWordWrap(true);
    moduleLabel->setText("Software Design and Implementation");
    moduleLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    moduleLabel->setAlignment(Qt::AlignTop);
    roomLabel->setWordWrap(true);
    roomLabel->setText((QString)room.c_str());
    timeslotLayout->rowStretch(1);
    timeslotLayout->addWidget(moduleLabel, 0, 0);
    timeslotLayout->addWidget(roomLabel, 1, 0);

    for (int w = 0; w < 2; w++) {
        timeslotLayout->itemAt(w)->widget()->setObjectName("ttSlotInfo");
    }
}

Lesson::~Lesson() {
    // cascading delete of all child widgets to free memory
    // unique_ptr? never heard of it
    delete timeslotBase;
};

void Lesson::AddToTimetableDisplay(Timetable *_timetable) {
    if (_timetable == nullptr) return;

    // determine row, column from starting hour of timeslot day
    int row, column;
    row = startTime.tm_hour;
    column = 6 + startTime.tm_wday;
    if (column > 6) column -= 6;

    _timetable->timetableCanvas->setCellWidget(row, column, timeslotBase);
    printf("%d\n", d[0]);
    _timetable->timetableCanvas->setSpan(0, 0, 2, 1);
}





#include <QScrollBar>

Timetable::Timetable(QWidget *_parentWidget) {
    // Setup timetable ui widgets
    timetableBase->setParent(_parentWidget);
    timetableLayout->addWidget(prevWeek, 0, 0, 2, 1, Qt::AlignRight);
    timetableLayout->addWidget(nextWeek, 0, 2, 2, 1, Qt::AlignLeft);
    timetableLayout->addWidget(timetableWeek, 0, 1, 1, 1, Qt::AlignJustify);
    timetableLayout->addWidget(timetableWeekDate, 1, 1, 1, 1, Qt::AlignJustify);
    timetableLayout->addWidget(timetableCanvas, 2, 0, 1, 3);

    // prevent user interaction / editing of the table cells
    timetableCanvas->setEditTriggers(QAbstractItemView::NoEditTriggers);
    timetableCanvas->setSelectionMode(QAbstractItemView::NoSelection);
    timetableCanvas->setCurrentCell(9, 0);

    // Apply labels to the columns
    QStringList headers {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
    timetableCanvas->setHorizontalHeaderLabels(headers);

    // apply hour section labels to the rows
    for (int h = 0; h < 24; h++) {
        std::string timeslotLabel  = std::to_string((h > 12) ? h - 12 : h); // block start time
        timeslotLabel += (h < 12 ? "am -> " : "pm -> ");                        // until
        timeslotLabel += std::to_string((h+1 > 12) ? h+1 - 12 : h+1);       // block end time
        timeslotLabel += ((h+1 < 12 || h+1 == 24) ? "am" : "pm");

        timetableCanvas->setRowHeight(h, 100);
        timetableCanvas->setVerticalHeaderItem(h, new QTableWidgetItem(timeslotLabel.c_str()));
        timetableCanvas->verticalHeaderItem(h)->setTextAlignment(Qt::AlignCenter);
    }

    ResetScroll();
}

Timetable::~Timetable() {
    // cascading delete of all child widgets to free memory
    delete timetableBase;
}

void Timetable::FetchLessons() {
    // Fetch lessons

    weekLessons.clear();

    // populate lessons

    duration d {2, 30};
    auto* l = new Lesson{nullptr, nullptr, "MAE124", "Tutorial", "2024-10-19", "15-00", d};
    weekLessons.push_back(l);
}

void Timetable::DisplayLessons() {
    for (auto& lesson : weekLessons) {
        lesson->AddToTimetableDisplay(this);
    }
}


void Timetable::ResetScroll() {
    timetableCanvas->setCurrentCell(9, 0);
    timetableCanvas->verticalScrollBar()->setSliderPosition(9);
}