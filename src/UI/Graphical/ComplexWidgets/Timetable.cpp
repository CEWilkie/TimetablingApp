//
// Created by cew05 on 17/10/2024.
//

#include "Timetable.h"

#include <iomanip>
#include <iostream>
#include <sstream>

using namespace SQLiteInterface;

TimetableSlot::TimetableSlot(const Lesson& _lessonRecord) {
    lesson = std::make_unique<Lesson>(_lessonRecord);

    // Add UI Elements into Layout
    base->get()->setObjectName("ttSlotBase");
    base->addWidget(moduleLabel, 0, 0, 1, 1);
    base->addWidget(roomLabel, 1, 0, 1, 1);

    // Set Info of UI Elements
    moduleLabel->setWordWrap(true);
    moduleLabel->setAlignment(Qt::AlignTop);
    moduleLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    moduleLabel->setObjectName("ttSlotInfo");
    moduleLabel->setText(lesson->GetModule()["name"]);

    roomLabel->setWordWrap(true);
    roomLabel->setObjectName("ttSlotInfo");
    roomLabel->setText((*lesson)["room"]);
}

TimetableSlot::~TimetableSlot() = default;

void TimetableSlot::AddToTimetableDisplay(TimetableWidget *_timetable) {
    if (_timetable == nullptr) return;

    tm startTime = lesson->GetStartTime();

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
    if (lesson->GetDuration()[0] > 1)
        _timetable->timetableCanvas->setSpan(row, column, lesson->GetDuration()[0], 1);
}




void TimetableSlot::RemoveFromTimetableDisplay(TimetableWidget *_timetable) {
    if (_timetable == nullptr) return;

    tm startTime = lesson->GetStartTime();

    // determine row, column from starting hour of timeslot day
    int row, column;
    row = startTime.tm_hour;
    column = (startTime.tm_wday > 0) ? startTime.tm_wday - 1 : 6;

    // remove the lesson widget from the table
    _timetable->timetableCanvas->setCellWidget(row, column, nullptr);
}

TimetableWidget::TimetableWidget(QWidget *_parentWidget) {
    // Setup timetable ui widgets
    base->get()->setParent(_parentWidget);
    base->addWidget(prevWeek, 0, 0, 2, 1, Qt::AlignRight);
    base->addWidget(nextWeek, 0, 2, 2, 1, Qt::AlignLeft);
    base->addWidget(timetableWeek, 0, 1, 1, 1, Qt::AlignJustify);
    base->addWidget(timetableWeekDate, 1, 1, 1, 1, Qt::AlignJustify);
    base->addWidget(resetWeek, 2, 1, 1, 1, Qt::AlignJustify);
    base->addWidget(timetableCanvas, 3, 0, 1, 3);
    base->addWidget(exportTimetable, 4, 2, 1, 1, Qt::AlignRight);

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

TimetableWidget::~TimetableWidget() = default;

void TimetableWidget::DisplayLessons() {
    // Remove current lessons
    for (auto& lesson : weekTimetabledLessons) {
        lesson->RemoveFromTimetableDisplay(this);
    }
    timetableCanvas->clearSpans();

    // populate timetable with retrieved lessons for this week
    CreateTimeslots();
    for (auto& lesson : weekTimetabledLessons) {
        lesson->AddToTimetableDisplay(this);
    }
}


void TimetableWidget::ResetScroll() {
    timetableCanvas->setCurrentCell(9, 0);
    timetableCanvas->verticalScrollBar()->setSliderPosition(9);
}


void TimetableWidget::SetLessons(const std::vector<Lesson>& _lessons) {
    weekLessons.clear();

    // Add in new lessons
    for (const auto& lesson : _lessons) {
        weekLessons.push_back(std::make_unique<Lesson>(lesson));
    }
}

void TimetableWidget::CreateTimeslots() {
    weekTimetabledLessons.clear();

    for (auto& lesson : weekLessons) {
        tm startTime = lesson->GetStartTime();
        time_t lessonStart = mktime(&startTime);
//        printf("weekstart: %s\n", asctime(&weekStart));

        // ensure lesson is scheduled for the current displayed week
        time_t weekStart_t = mktime(&weekStart);
        double secondsSinceWeekStart = std::difftime(lessonStart, weekStart_t);
        if (lessonStart < weekStart_t || secondsSinceWeekStart >= (7 * 60 * 60 * 24)) {
//            printf("lesson: %s %f\n",  asctime(&startTime), secondsSinceWeekStart);
            continue;
        }

//        printf("lesson: %s\n",  asctime(&startTime));

        // Create timeslot for lesson
        weekTimetabledLessons.push_back(std::make_unique<TimetableSlot>(*lesson));
    }
}


void TimetableWidget::IncrementWeek(int _inc) {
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


void TimetableWidget::UpdateWeekLabels() {
    std::string label = "Academic Week " + std::to_string(week);
    timetableWeek->setText(label.c_str());

    label = "Week beginning: " + std::to_string(weekStart.tm_mday) + " of " + std::to_string(weekStart.tm_mon + 1);
    timetableWeekDate->setText(label.c_str());
}


tm TimetableWidget::GetAcademicYearFor(tm& _date)
{
    return *localtime(nullptr);
}

void TimetableWidget::SetToCurrentWeek() {

}


Lesson* TimetableWidget::GetSelectedLesson() const {
    int row = timetableCanvas->currentRow();
    int col = timetableCanvas->currentColumn();

    for (const auto& lesson : weekLessons) {
        tm startTime = lesson->GetStartTime();
        int lessonRow = startTime.tm_hour;
        int lessonCol = (startTime.tm_wday > 0) ? startTime.tm_wday - 1 : 6;

        if (row != lessonRow) continue;
        if (col != lessonCol) continue;

        return lesson.get();
    }

    return nullptr;
}
