//
// Created by cew05 on 08/04/2025.
//

#ifndef TIMETABLINGAPP_APITIME_H
#define TIMETABLINGAPP_APITIME_H

namespace Timetabling::Time {
    // defs
    static const time_t DAY_SECONDS = (60*60*24);

    // Time Comparisons
    int getDifference(QDateTime *_start, QDateTime *_end);
    int daysDifference(QDateTime *_start, QDateTime *_end);
    bool withinDates(QDateTime *_start, QDateTime *_end, QDateTime *_someDate);

    // Date normalisation and standardisation
    QDateTime normaliseDate(const QDateTime *_someDate);
    QDateTime makeSafeDate(const QDateTime *_someDate);

    // Academic Date Info
    QDateTime getAcademicStart(const QDateTime *_someDate);
    int getAcademicWeek(const QDateTime *_someDate);
    QDateTime getWeekStart(const QDateTime *_someDate);
    QDateTime getWeekStart(int _academicYearStart, int _academicWeek);

    // Time to String Conversions
    std::string getTimeString(const tm& _someDate);
    std::string getDateTimeString(const QDateTime& _someDate);
    std::string getDateString(const QDate& _someDate);
    std::string getLongDateString(const QDate& _someDate);
    std::string getTimeString(const QTime& _someTime);
    std::string getLongTimeString(const QTime& _someTime);

    // String to Time conversions
    QDateTime getDateTime(const std::string& _timeStr);
    QDate getDate(const std::string& _dateStr);
    QTime getTime(const std::string& _timeStr);
}

#endif //TIMETABLINGAPP_APITIME_H
