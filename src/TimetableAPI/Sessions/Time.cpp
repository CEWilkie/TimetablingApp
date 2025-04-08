//
// Created by cew05 on 05/04/2025.
//

#include "../TimetableAPI.h"

#include <iostream>
#include <iomanip>
#include <cmath>

using namespace Timetabling;

double Time::timeDifference(tm* _start, tm* _end) {
    time_t start_t = mktime(_start == nullptr ? localtime(nullptr) : _start);
    time_t end_t = mktime(_end == nullptr ? localtime(nullptr) : _end);

    // Full days difference, round down. May be negative
    double secondsSince = std::difftime(start_t, end_t);
    return (secondsSince / DAY_SECONDS);
}

int Time::daysDifference(tm* _start, tm* _end) {
    return std::floor(timeDifference(_start, _end));
}

bool Time::withinDates(tm* _start, tm* _end, tm* _someDate) {
    time_t start_t = mktime(_start);
    time_t end_t = mktime(_end);
    time_t date_t = mktime(_someDate);

    return start_t < date_t && date_t < end_t;
}

tm Time::normaliseDate(const tm* _someDate) {
    tm date = makeSafeDate(_someDate);

    date.tm_hour = 0;
    date.tm_min = 0;
    date.tm_sec = 0;
    return date;
}

tm Time::makeSafeDate(const tm* _someDate) {
    if (_someDate == nullptr)
    {
        time_t now = std::time(nullptr);
        return *localtime(&now);
    }

    return *_someDate;
}

tm Time::getAcademicStart(const tm* _someDate) {
    tm date = normaliseDate(_someDate);

    // Assume first of august of given date's year
    tm academicStart = date;
    std::istringstream ss("01-08 00:00:00");
    ss >> std::get_time(&academicStart, "%d-%m %T");

    // If provided date before first of aug, then reduce academic start year by 1
    if (mktime(&academicStart) > mktime(&date))
        academicStart.tm_year -= 1;

    return getWeekStart(&academicStart);
}

int Time::getAcademicWeek(const tm* _someDate) {
    tm date = makeSafeDate(_someDate);

    // Get start of the academic year for given date
    tm academicYear = getAcademicStart(&date);
    int daysSinceStart = daysDifference(&date, &academicYear);

    // Academic Week
    return int(daysSinceStart / 7.0) + 1;
}

tm Time::getWeekStart(const tm* _someDate) {
    tm date = makeSafeDate(_someDate);

    tm weekStart = date;
    time_t weekStart_t = std::mktime(&weekStart);

    // Force Monday
    if (weekStart.tm_wday != 1)
    {
        int subDays = (weekStart.tm_wday > 0) ? weekStart.tm_wday - 1 : 6;
        weekStart_t -= (subDays * DAY_SECONDS);
        weekStart = *localtime(&weekStart_t);
    }

    // Remove time
    return normaliseDate(&weekStart);
}

tm Time::getWeekStart(const int _academicYearStart, const int _academicWeek) {
    // Get start date of academic year
    tm academicYear = tm{0,0,0,1,8,_academicYearStart-1900};
    academicYear = getAcademicStart(&academicYear);

    // Add n weeks to start date
    time_t academicYear_t = mktime(&academicYear);
    academicYear_t += (_academicWeek * DAY_SECONDS * 7);

    tm weekStart = *localtime(&academicYear_t);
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
    return QDateTime::fromString(QString(_timeStr.c_str()), "dd-MM-yyyy hh:mm");
}

QTime Time::getDuration(const std::string &_timeStr)
{
    return QTime::fromString(QString(_timeStr.c_str()), "hh:mm");
}