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

    std::string startDateTime = _startDate + " " + _startTime;
    std::istringstream dateStream(_startDate + " " + _startTime);
    dateStream >> std::get_time(&startTime, "%d-%m-%Y %H:%M");

    std::cout << std::put_time(&startTime, "%c") << std::endl;

    d = _duration;
    while (d[1] >= 60) {
        //if for whatever reason the user gives a number of mins more than 60, properly convert to hours
        d[0]++;
        d[1] -= 60;
    }
    if (d[1] >= 30) {
        // round up to nearest hour
        d[0]++;
        d[1] = 0;
    }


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

Lesson::~Lesson() = default;

void Lesson::AddToTimetableDisplay(Timetable *_timetable) {
    if (_timetable == nullptr) return;

    // ensure lesson is scheduled for the current displayed week
    time_t week = mktime(&_timetable->weekStart);
    std::cout << std::put_time(&_timetable->weekStart, "%c") << std::endl;
    time_t t = mktime(&startTime);
    if (t < week || t > week + time_t(7*60*60*24)) return;

    // determine row, column from starting hour of timeslot day
    int row, column;
    row = startTime.tm_hour - 1;
    column = (startTime.tm_wday > 0) ? startTime.tm_wday - 1 : 6;

//    auto* l = new Lesson{nullptr, nullptr, "MAE124", "Tutorial", "20-10-2024", "15-00", d};
    _timetable->timetableCanvas->setCellWidget(row, column, timeslotBase.get());
    _timetable->timetableCanvas->setSpan(row, column, d[0], 1);
}




void Lesson::RemoveFromTimetableDisplay(Timetable *_timetable) {
    if (_timetable == nullptr) return;

    // determine row, column from starting hour of timeslot day
    int row, column;
    row = startTime.tm_hour - 1;
    column = (startTime.tm_wday > 0) ? startTime.tm_wday - 1 : 6;

    // remove the lesson widget from the table
    _timetable->timetableCanvas->setCellWidget(row, column, nullptr);
}




#include <QScrollBar>

Timetable::Timetable(QWidget *_parentWidget) {
    // Setup timetable ui widgets
    timetableBase->setParent(_parentWidget);
    timetableLayout->addWidget(prevWeek, 0, 0, 2, 1, Qt::AlignRight);
    timetableLayout->addWidget(nextWeek, 0, 2, 2, 1, Qt::AlignLeft);
    timetableLayout->addWidget(timetableWeek, 0, 1, 1, 1, Qt::AlignJustify);
    timetableLayout->addWidget(timetableWeekDate, 1, 1, 1, 1, Qt::AlignJustify);
    timetableLayout->addWidget(resetWeek, 2, 1, 1, 1, Qt::AlignJustify);
    timetableLayout->addWidget(timetableCanvas, 3, 0, 1, 3);
    timetableLayout->addWidget(exportTimetable, 4, 2, 1, 1, Qt::AlignRight);
    timetableLayout->addWidget(moduleSearchLabel, 4, 0, 1, 1, Qt::AlignRight);
    timetableLayout->addWidget(moduleSelect, 4, 1, 1, 1, Qt::AlignJustify);
    timetableLayout->addWidget(teacherSearchLabel, 5, 0, 1, 1, Qt::AlignRight);
    timetableLayout->addWidget(teacherSelect, 5, 1, 1, 1, Qt::AlignJustify);

    // prevent user interaction / editing of the table cells
    timetableCanvas->setEditTriggers(QAbstractItemView::NoEditTriggers);
    timetableCanvas->setSelectionMode(QAbstractItemView::NoSelection);
    timetableCanvas->setCurrentCell(9, 0);

    // Apply labels to the columns
    QStringList headers {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
    timetableCanvas->setHorizontalHeaderLabels(headers);
    for (int h = 0; h < headers.size(); h++) {
        timetableCanvas->setColumnWidth(h, 100);
    }

    // apply hour section labels to the rows
    for (int h = 0; h < 24; h++) {
        std::string timeslotLabel  = std::to_string((h > 12) ? h - 12 : h); // block start time
        timeslotLabel += (h < 12 ? "am -> " : "pm -> ");                        // until
        timeslotLabel += std::to_string((h+1 > 12) ? h+1 - 12 : h+1);       // block end time
        timeslotLabel += ((h+1 < 12 || h+1 == 24) ? "am" : "pm");

        timetableCanvas->setRowHeight(h, 50);
        timetableCanvas->setVerticalHeaderItem(h, new QTableWidgetItem(timeslotLabel.c_str()));
        timetableCanvas->verticalHeaderItem(h)->setTextAlignment(Qt::AlignCenter);
    }

    ResetScroll();
    SetToCurrentWeek();
    UpdateWeekLabels();

    // Connect widget functions
    QObject::connect(prevWeek, &QPushButton::clicked, [this]{ IncrementWeek(-1);});
    QObject::connect(nextWeek, &QPushButton::clicked, [this]{ IncrementWeek(1);});
    QObject::connect(resetWeek, &QPushButton::clicked, [this]{SetToCurrentWeek(); FetchLessons();});
}

Timetable::~Timetable() = default;

void Timetable::FetchLessons() {
    // remove previous retrieved lessons from storage and from table widgets
    for (auto& lesson : weekLessons) {
        lesson->RemoveFromTimetableDisplay(this);
    }
    weekLessons.clear();
    timetableCanvas->clearSpans();

    // Fetch lessons

    duration d {2, 0};
    auto* l = new Lesson{nullptr, nullptr, "SAT", "Tutorial", "19-10-2024", "9:00", d};
    weekLessons.emplace_back(l);
    l = new Lesson{nullptr, nullptr, "SUN", "Tutorial", "20-10-2024", "15:00", d};
    weekLessons.emplace_back(l);
    l = new Lesson{nullptr, nullptr, "MON", "Tutorial", "21-10-2024", "17:00", d};
    weekLessons.emplace_back(l);
    l = new Lesson{nullptr, nullptr, "TUE", "Tutorial", "22-10-2024", "12:00", d};
    weekLessons.emplace_back(l);
    l = new Lesson{nullptr, nullptr, "WED", "Tutorial", "23-10-2024", "13:00", d};
    weekLessons.emplace_back(l);
    l = new Lesson{nullptr, nullptr, "THU", "Tutorial", "24-10-2024", "11:00", d};
    weekLessons.emplace_back(l);
    l = new Lesson{nullptr, nullptr, "FRI", "Tutorial", "25-10-2024", "15:00", d};
    weekLessons.emplace_back(l);

    // Now display the fetched lessons
    DisplayLessons();
}

void Timetable::DisplayLessons() {
    // populate timetable with retrieved lessons
    for (auto& lesson : weekLessons) {
        lesson->AddToTimetableDisplay(this);
    }
}


void Timetable::ResetScroll() {
    timetableCanvas->setCurrentCell(9, 0);
    timetableCanvas->verticalScrollBar()->setSliderPosition(9);
}


void Timetable::IncrementWeek(int _inc) {
    if (week + _inc < 1) return;
    if (week + _inc > 53) return;

    // increment week by +-1
    week += _inc;

    // increment week start date by 7 days
    auto nwst = mktime(&weekStart) + time_t(_inc*7*60*60*24);
    weekStart = *localtime(&nwst);

    // Update dates
    UpdateWeekLabels();

    // Fetch lessons for the new week
    ResetScroll();
    FetchLessons();
}


void Timetable::UpdateWeekLabels() {
    std::string label = "Academic Week " + std::to_string(week);
    timetableWeek->setText(label.c_str());

    label = "Week beginning: " + std::to_string(weekStart.tm_mday) + " of " + std::to_string(weekStart.tm_mon + 1);
    timetableWeekDate->setText(label.c_str());
}

void Timetable::SetToCurrentWeek() {
//    tm testTm {0,0,0,5,7,124};
//    time_t now = std::mktime(&testTm);
    // taking current date
    time_t now = std::time(nullptr);

    // start date of year
    tm *acYearStart = localtime(&now);
    std::istringstream ss("01-08 00:00:00"); // first of august
    ss >> std::get_time(acYearStart, "%d-%m %T");
    time_t acYearStartTime = std::mktime(acYearStart);

    // difference of times returned in seconds, convert to days since august 1st
    double daysSinceStart = std::difftime(now, acYearStartTime) / (60 * 60 * 24);
    double rawDaysSinceStart = daysSinceStart;

    // If the number of days is negative, subtract a year to get previous calendar year.
    if (daysSinceStart < 0) {
        acYearStart->tm_year -= 1;
        acYearStartTime = std::mktime(acYearStart);
        daysSinceStart = std::difftime(now, acYearStartTime) / (60 * 60 * 24);
    }

    // account for start date of week might be offset by some days (not monday)
    if (acYearStart->tm_wday != 1) {
        daysSinceStart += acYearStart->tm_wday - 1;
    }

//    printf("days since: %f week: %f\n", daysSinceStart, (daysSinceStart/7.0) + 1);
//    std::cout << std::put_time(&testTm, "%c") << std::endl;
//    std::cout << std::put_time(acYearStart, "%c") << std::endl;

    // set week
    week = int(daysSinceStart / 7.0) + 1;

    printf("NOW: %lld\n", now);

    auto t = acYearStartTime + time_t(rawDaysSinceStart*60*60*24);
    auto seconds = time_t((rawDaysSinceStart - (int)rawDaysSinceStart) * 60 * 60 * 24);
    now = now - seconds;

    printf("%lld", seconds);
    printf("NOW: %lld\n", now);

    weekStart = *localtime(&now);
    if (weekStart.tm_wday != 1) {
        int subDays = (weekStart.tm_wday > 0) ? weekStart.tm_wday - 1 : 6;
        t -= subDays*60*60*24;
        t -= seconds;
        weekStart = *localtime(&t);
    }

    std::cout << std::put_time(&weekStart, "%c") << std::endl;

    UpdateWeekLabels();
}
