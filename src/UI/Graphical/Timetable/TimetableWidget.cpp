//
// Created by cew05 on 09/04/2025.
//

#include "TimetableWidget.h"

#include "Sessions/Session.h"

#include <QScrollBar>

using namespace Timetabling;

TimetableWidget::TimetableWidget(QWidget *_parent) : Timetabling::Timetable::Timetable({})
{
    // Setup timetable ui widgets
    base->setParent(_parent);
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

    // Sets to current week by default
    setWeek(Time::getAcademicWeek(nullptr));
    resetScroll();
    updateWeekLabels();



    // Connect widget functions
    QObject::connect(prevWeek, &QPushButton::clicked, [this]{ incWeek(-1); updateWeekDisplay(); });
    QObject::connect(nextWeek, &QPushButton::clicked, [this]{ incWeek(1); updateWeekDisplay(); });
    QObject::connect(resetWeek, &QPushButton::clicked, [this]{ setToCurrentWeek(); updateWeekDisplay();});
}

TimetableWidget::~TimetableWidget() {

}

void TimetableWidget::setSessions(Timetabling::Sessions::Sessions &_sessions)
{
    allSessions = _sessions;
    loadWeeklySessions();
}

void TimetableWidget::updateWeekDisplay()
{
    clearTimetable();
    sessionWidgets.clear();

    for (auto& session : weekSessions) {
        displaySession(session);
    }
}

void TimetableWidget::updateWeekLabels()
{
    std::string label = "Academic Week " + std::to_string(getWeek());
    timetableWeek->setText(label.c_str());

    QDateTime weekStart = getWeekStart();
    label = "Week beginning: " + std::to_string(weekStart.date().day()) + " of " + std::to_string(weekStart.date().month());
    timetableWeekDate->setText(label.c_str());
}

void TimetableWidget::setToCurrentWeek()
{
    setWeek(Time::getAcademicWeek(nullptr));
}

void TimetableWidget::resetScroll()
{
    timetableCanvas->setCurrentCell(9, 0);
    timetableCanvas->verticalScrollBar()->setSliderPosition(9);
}

Timetabling::Sessions::Session *TimetableWidget::getSelectedLesson()
{
    int row = timetableCanvas->currentRow();
    int column = timetableCanvas->currentColumn();

    for (auto& session : sessionWidgets)
    {
        auto startTime = session.session.startTime();
        int row_s, column_s;
        row_s = startTime.time().hour();
        column_s = startTime.date().dayOfWeek() - 1;

        if (row != row_s || column != column_s) continue;

        return &session.session;
    }

    return nullptr;
}

void TimetableWidget::displaySession(Timetabling::Sessions::Session &_session)
{
    QDateTime weekstart = getWeekStart(), weekEnd = weekstart.addDays(7);
    QDateTime sessionTime = _session.startTime();

    // For sessions within the start time
    if (!Time::withinDates(&weekstart, &weekEnd, &sessionTime)) return;

    // Creates  info widget for session
    SessionWidget widget = SessionWidget(_session);
    sessionWidgets.push_back(std::move(widget));

    // Position of the session in timetable grid
    int row, column;
    row = sessionTime.time().hour();
    column = sessionTime.date().dayOfWeek() - 1;

    // Place timeslot into timetable
    timetableCanvas->setCellWidget(row, column, widget.base.get());
    if (_session.duration().hour() > 1)
        timetableCanvas->setSpan(row, column, _session.duration().hour(), 1);
}

void TimetableWidget::clearTimetable()
{
    timetableCanvas->clear();
    timetableCanvas->clearSpans();

    sessionWidgets.clear();
}

SessionWidget::SessionWidget(Timetabling::Sessions::Session _session)
{
    session = _session;
    base = std::make_unique<BaseWidget>();

    base->setObjectName("ttSlotBase");
    base->addWidget(moduleLabel, 0, 0, 1, 1);
    base->addWidget(roomLabel, 1, 0, 1, 1);

    // Set Info of UI Elements
    moduleLabel->setWordWrap(true);
    moduleLabel->setAlignment(Qt::AlignTop);
    moduleLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    moduleLabel->setObjectName("ttSlotInfo");
    moduleLabel->setText(session.module()->name().c_str());

    roomLabel->setWordWrap(true);
    roomLabel->setObjectName("ttSlotInfo");
    roomLabel->setText(std::to_string(session.roomID()).c_str());
}
