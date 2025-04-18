//
// Created by cew05 on 05/04/2025.
//

#include "TimetableAPI.h"

#include <iostream>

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
    time_t start_t = makeSafeDate(_start).toSecsSinceEpoch();
    time_t end_t = makeSafeDate(_end).toSecsSinceEpoch();
    time_t date_t = makeSafeDate(_someDate).toSecsSinceEpoch();

    return start_t <= date_t && date_t < end_t;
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
    QDateTime academicStart = {Time::getDate(dateStr), QTime{}};

    // If provided date before first of aug, then reduce academic start year by 1
    if (academicStart.toSecsSinceEpoch() > date.toSecsSinceEpoch())
        academicStart = academicStart.addYears(-1);

    return getWeekStart(&academicStart);
}

int Time::getAcademicWeek(const QDateTime *_someDate) {
    QDateTime date = makeSafeDate(_someDate);

    // Get start of the academic year for given date
    QDateTime academicYear = getAcademicStart(&date);
    int daysSinceStart = daysDifference(&academicYear, &date);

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
    QDateTime academicYear = {Time::getDate(dateStr), QTime{}};
    academicYear = getAcademicStart(&academicYear);

    // Add n weeks to start date
    QDateTime weekStart = academicYear.addDays((_academicWeek-1) * 7);

    // Ensure it is a Monday
    return getWeekStart(&weekStart);
}

std::string Time::getTimeString(const tm& _someDate) {
    const size_t buffSize = 100;
    char buff[buffSize];
    asctime_s(buff, buffSize, &_someDate);

    return buff;
}


/*
 * Conversions from Str to and from QDateTime / QTime
 */

const std::string dateFormat = "dd-MM-yyyy";
const std::string dateFormatLong = "dddd dd, MMM yyyy";
const std::string timeFormat = "HH:mm";
const std::string timeFormatLong = "HH:mm:ss";

std::string Time::getDateTimeString(const QDateTime &_someDate)
{
    return formatStr("{} {}", getDateString(_someDate.date()), getTimeString(_someDate.time()));
}

std::string Time::getDateString(const QDate &_someDate)
{
    return _someDate.toString(dateFormat.c_str()).toStdString();
}

std::string Time::getLongDateString(const QDate &_someDate)
{
    return _someDate.toString(dateFormatLong.c_str()).toStdString();
}

std::string Time::getTimeString(const QTime &_someTime)
{
    return _someTime.toString(timeFormat.c_str()).toStdString();
}

std::string Time::getLongTimeString(const QTime &_someTime)
{
    return _someTime.toString(timeFormatLong.c_str()).toStdString();
}

QDateTime Time::getDateTime(const std::string &_timeStr)
{
    if (_timeStr.empty()) return makeSafeDate(nullptr);

    std::string format = formatStr("{} {}", dateFormat, timeFormat);
    return QDateTime::fromString(_timeStr.c_str(), format.c_str());
}

QDate Time::getDate(const std::string &_dateStr)
{
    if (_dateStr.empty()) return makeSafeDate(nullptr).date();

    return QDate::fromString(_dateStr.c_str(), dateFormat.c_str());
}

QTime Time::getTime(const std::string &_timeStr)
{
    return QTime::fromString(_timeStr.c_str(), timeFormat.c_str());
}