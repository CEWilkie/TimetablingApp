//
// Created by cew05 on 05/04/2025.
//

#include "TimetableAPI.h"

#include <iostream>
#include <iomanip>
#include <cmath>

using namespace Timetabling;

int Time::getDifference(QDateTime *_start, QDateTime *_end)
{
    QDateTime start = makeSafeDate(_start);
    QDateTime end = makeSafeDate(_end);

    return (int)start.secsTo(end);
}

int Time::daysDifference(QDateTime *_start, QDateTime *_end)
{
    int64_t secsDifference = getDifference(_start, _end);
    double daysDifference = secsDifference / DAY_SECONDS;

    // Full days difference, round down
    return std::floor(daysDifference);
}

bool Time::withinDates(QDateTime *_start, QDateTime *_end, QDateTime *_someDate)
{
    time_t start_t = makeSafeDate(_start).currentSecsSinceEpoch();
    time_t end_t = makeSafeDate(_end).currentSecsSinceEpoch();
    time_t date_t = makeSafeDate(_someDate).currentSecsSinceEpoch();

    return start_t < date_t && date_t < end_t;
}

QDateTime Time::normaliseDate(const QDateTime *_someDate)
{
    // Get safe date and set time to 0
    QDateTime dt = makeSafeDate(_someDate);

    dt.setTime(QTime{0,0,0,0});
    return dt;
}

QDateTime Time::makeSafeDate(const QDateTime *_someDate)
{
    return (_someDate == nullptr ? QDateTime::currentDateTime() : *_someDate);
}

QDateTime Time::getAcademicStart(const QDateTime *_someDate) {
    QDateTime date = normaliseDate(_someDate);

    // Assume first of august of given date's year
    std::string dateStr = "01-08-" + std::to_string(date.date().year());
    QDateTime academicStart = QDateTime::fromString(QString(dateStr.c_str()), "dd-MM-yyyy");

    // If provided date before first of aug, then reduce academic start year by 1
    if (academicStart.toSecsSinceEpoch() > date.toSecsSinceEpoch())
        academicStart = academicStart.addYears(-1);

    return getWeekStart(&academicStart);
}

int Time::getAcademicWeek(const QDateTime *_someDate) {
    QDateTime date = makeSafeDate(_someDate);

    // Get start of the academic year for given date
    QDateTime academicYear = getAcademicStart(&date);
    int daysSinceStart = daysDifference(&date, &academicYear);

    // Academic Week
    return int(daysSinceStart / 7.0) + 1;
}

QDateTime Time::getWeekStart(const QDateTime *_someDate) {
    QDateTime date = makeSafeDate(_someDate);

    // Assume week starts on given date
    QDateTime weekStart = date;

    // If not monday
    if (weekStart.date().dayOfWeek() != 1)
    {
        int subDays = weekStart.date().dayOfWeek() - 1;
        weekStart = weekStart.addDays(-subDays);
    }

    return normaliseDate(&weekStart);
}

QDateTime Time::getWeekStart(const int _academicYearStart, const int _academicWeek) {
    // Get start date of academic year
    std::string dateStr = "01-08-"+std::to_string(_academicYearStart);
    QDateTime academicYear = QDateTime::fromString(QString(dateStr.c_str()), "dd-MM-yyyy");
    academicYear = getAcademicStart(&academicYear);

    // Add n weeks to start date
    QDateTime weekStart = academicYear.addDays(_academicWeek * 7);

    // Ensure it is a Monday
    return getWeekStart(&weekStart);
}

std::string Time::getTimeString(const tm& _someDate) {
    const size_t buffSize = 100;
    char buff[buffSize];
    asctime_s(buff, buffSize, &_someDate);

    return buff;
}

std::string Time::getTimeString(const QDateTime &_someDate)
{
    return _someDate.toString("dd-MM-yyyy hh:mm").toStdString();
}

std::string Time::getDurationStr(const QTime &_someTime)
{
    return _someTime.toString("hh:mm").toStdString();
}

QDateTime Time::getDateTime(const std::string &_timeStr)
{
    if (_timeStr.empty())
    {
        tm now = *localtime(nullptr);
        return QDateTime::fromSecsSinceEpoch(mktime(&now));
    }

    return QDateTime::fromString(QString(_timeStr.c_str()), "dd-MM-yyyy hh:mm");
}

QTime Time::getDuration(const std::string &_timeStr)
{
    return QTime::fromString(QString(_timeStr.c_str()), "hh:mm");
}