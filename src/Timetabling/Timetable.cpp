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
    moduleLabel->setMinimumHeight(15);
    moduleLabel->setText("Software Design and Implementation");
    teacherLabel->setWordWrap(true);
    teacherLabel->setText("Peter Blanchfield");
    roomLabel->setWordWrap(true);
    roomLabel->setText((QString)room.c_str());
    packingLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    timeslotLayout->rowStretch(1);
    timeslotLayout->addWidget(moduleLabel, 0, 0);
    timeslotLayout->addWidget(teacherLabel, 1, 0);
    timeslotLayout->addWidget(roomLabel, 2, 0);
    timeslotLayout->addWidget(packingLabel, 3, 0);

    for (int w = 0; w < 4; w++) {
        timeslotLayout->itemAt(w)->widget()->setObjectName("ttSlotInfo");
    }
}

Lesson::~Lesson() = default;

void Lesson::AddToTimetableDisplay(Timetable *_timetable) {
    if (_timetable == nullptr) return;

    _timetable->timetableCanvas->setCellWidget(0, 0, timeslotBase);
    printf("%d\n", d[0]);
    _timetable->timetableCanvas->setSpan(0, 0, 2, 1);
}







Timetable::Timetable(QWidget *_parentWidget) {
    // prevent user interaction / editing of the table cells
    timetableCanvas->setParent(_parentWidget);
    timetableCanvas->setEditTriggers(QAbstractItemView::NoEditTriggers);
    timetableCanvas->setSelectionMode(QAbstractItemView::NoSelection);

    // Apply labels to the columns
    QStringList headers {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
    timetableCanvas->setHorizontalHeaderLabels(headers);
    headers = {};

    // apply hour section labels to the rows
    for (int h = 0; h < 24; h++) {
        timetableCanvas->setRowHeight(h, 50);
        std::string timeslotLabel  = std::to_string((h > 12) ? h - 12 : h); // block start time
        timeslotLabel += (h < 12 ? "am -> " : "pm -> ");                        // until
        timeslotLabel += std::to_string((h+1 > 12) ? h+1 - 12 : h+1);       // block end time
        timeslotLabel += ((h+1 < 12 || h+1 == 24) ? "am" : "pm");
        headers.push_back(QString(timeslotLabel.c_str()));
    }
    timetableCanvas->setVerticalHeaderLabels(headers);
}



void Timetable::FetchLessons() {
    // Fetch lessons

    weekLessons.clear();

    // populate lessons

    duration d {2, 30};
    Lesson l{nullptr, nullptr, "MAE124", "Tutorial", "2024-10-17", "15-00", d};
    weekLessons.push_back(&l);
}

void Timetable::DisplayLessons() {
    for (auto& lesson : weekLessons) {
        lesson->AddToTimetableDisplay(this);
    }
}