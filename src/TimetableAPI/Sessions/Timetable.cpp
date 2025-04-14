//
// Created by cew05 on 08/04/2025.
//

#include "Timetable.h"

using namespace Timetabling::Timetable;

Timetable::Timetable(int _week, int _year, const Sessions::Sessions &_allSessions)
{
    academicWeek = _week;
    academicYear = _year;
    allSessions = _allSessions;
}

Timetable::Timetable(const Sessions::Sessions &_allSessions)
: Timetable(Time::getAcademicWeek(nullptr),
            Time::getAcademicStart(nullptr).date().year(),
            allSessions)
{}

void Timetable::loadWeeklySessions()
{
    weekSessions.clear();

    QDateTime weekStart = getWeekStart();
    QDateTime weekEnd = weekStart.addDays(7);

    for (auto& session : allSessions)
    {
        // Ensure session is within the start/end of the week
        QDateTime startTime = session.startTime();
        bool within = Time::withinDates(&weekStart, &weekEnd, &startTime);
        if (!within) continue;

        // add to week sessions
        weekSessions.push_back(session);
    }
}

Timetabling::Sessions::Sessions Timetable::getWeekSessions()
{
    return weekSessions;
}

void Timetable::setWeek(int _week)
{
    _week = std::max(_week, 1);
    _week = std::min(_week, 53);
    academicWeek = _week;

    loadWeeklySessions();
}

void Timetable::incWeek(int _inc)
{
    academicWeek += _inc;

    loadWeeklySessions();
}

int Timetable::getWeek()
{
    return academicWeek;
}

QDateTime Timetable::getWeekStart()
{
    return Time::getWeekStart(academicWeek, academicYear);
}

void Timetable::setYear(int _year)
{
    academicYear = _year;

    loadWeeklySessions();
}

void Timetable::incYear(int _inc)
{
    academicYear += _inc;

    loadWeeklySessions();
}

int Timetable::getYear()
{
    return academicYear;
}