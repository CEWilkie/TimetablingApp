//
// Created by cew05 on 17/10/2024.
//

#include "Timetable.h"

#include <iomanip>
#include <iostream>
#include <sstream>

TimetableSlot::TimetableSlot(const Lesson& _lesson) {
    lesson = std::make_unique<Lesson>(_lesson);

    // Add UI Elements into Layout
    base->get()->setObjectName("ttSlotBase");
    base->addWidget(moduleLabel, 0, 0, 1, 1);
    base->addWidget(roomLabel, 1, 0, 1, 1);

    // Set Info of UI Elements
    moduleLabel->setWordWrap(true);
    moduleLabel->setAlignment(Qt::AlignTop);
    moduleLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    moduleLabel->setObjectName("ttSlotInfo");
    moduleLabel->setText(lesson->GetModule()->GetName().c_str());

    roomLabel->setWordWrap(true);
    roomLabel->setObjectName("ttSlotInfo");
    roomLabel->setText((QString)lesson->GetRoom().c_str());
}

TimetableSlot::~TimetableSlot() = default;

void TimetableSlot::AddToTimetableDisplay(Timetable *_timetable) {
    if (_timetable == nullptr) return;

    tm startTime = lesson->GetTimeslot().first;

    // ensure lesson is scheduled for the current displayed week
    time_t weekStart = mktime(&_timetable->weekStart);
    time_t lessonStart = mktime(&startTime);
    if (lessonStart < weekStart || lessonStart > weekStart + time_t(7 * 60 * 60 * 24)) return;

    // determine row, column from starting hour of timeslot day
    int row, column;
    row = startTime.tm_hour;
    column = (startTime.tm_wday > 0) ? startTime.tm_wday - 1 : 6;

    // Place timeslot into timetable
    _timetable->timetableCanvas->setCellWidget(row, column, base->get());
    if (lesson->GetTimeslot().second[0] > 1)
        _timetable->timetableCanvas->setSpan(row, column, lesson->GetTimeslot().second[0], 1);
}




void TimetableSlot::RemoveFromTimetableDisplay(Timetable *_timetable) {
    if (_timetable == nullptr) return;

    tm startTime = lesson->GetTimeslot().first;

    // determine row, column from starting hour of timeslot day
    int row, column;
    row = startTime.tm_hour;
    column = (startTime.tm_wday > 0) ? startTime.tm_wday - 1 : 6;

    // remove the lesson widget from the table
    _timetable->timetableCanvas->setCellWidget(row, column, nullptr);
}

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
    QObject::connect(resetWeek, &QPushButton::clicked, [this]{SetToCurrentWeek(); DisplayLessons();});
}

Timetable::~Timetable() = default;

void Timetable::DisplayLessons() {
    // Remove current lessons
    for (auto& lesson : weekTimetabledLessons) {
        lesson->RemoveFromTimetableDisplay(this);
    }
    timetableCanvas->clearSpans();

    CreateTimeslots();

    // populate timetable with retrieved lessons for this week
    for (auto& lesson : weekTimetabledLessons) {
        lesson->AddToTimetableDisplay(this);
    }
}


void Timetable::ResetScroll() {
    timetableCanvas->setCurrentCell(9, 0);
    timetableCanvas->verticalScrollBar()->setSliderPosition(9);
}


void Timetable::SetLessons(const Lesson::list &_lessons) {
    weekLessons.clear();

    // Add in new lessons
    for (const auto& lesson : _lessons) {
        weekLessons.push_back(std::make_unique<Lesson>(lesson));
    }
}

void Timetable::CreateTimeslots() {
    weekTimetabledLessons.clear();

    for (auto& lesson : weekLessons) {
        tm startTime = lesson->GetTimeslot().first;

        // ensure lesson is scheduled for the current displayed week
        time_t weekStart_t = mktime(&weekStart);
        time_t lessonStart = mktime(&startTime);
        if (lessonStart < weekStart_t || lessonStart > weekStart_t + time_t(7 * 60 * 60 * 24))
            continue;

        // Create timeslot for lesson
        weekTimetabledLessons.push_back(std::make_unique<TimetableSlot>(*lesson));
    }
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

    // Display lessons of the new week
    ResetScroll();
    DisplayLessons();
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

    // set week
    week = int(daysSinceStart / 7.0) + 1;

    auto t = acYearStartTime + time_t(rawDaysSinceStart*60*60*24);
    auto seconds = time_t((rawDaysSinceStart - (int)rawDaysSinceStart) * 60 * 60 * 24);
    now = now - seconds;

    weekStart = *localtime(&now);
    if (weekStart.tm_wday != 1) {
        int subDays = (weekStart.tm_wday > 0) ? weekStart.tm_wday - 1 : 6;
        t -= subDays*60*60*24;
        t -= seconds;
        weekStart = *localtime(&t);
    }

    UpdateWeekLabels();
}
