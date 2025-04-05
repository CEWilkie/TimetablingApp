//
// Created by cew05 on 05/04/2025.
//

#ifndef TIMETABLINGAPP_TIMETABLEAPI_H
#define TIMETABLINGAPP_TIMETABLEAPI_H

#include "SQLiteInterface.h"

namespace Timetabling
{
    using namespace SQLiteInterface;

    namespace Time {
        // defs
        static const time_t DAY_SECONDS = (60*60*24);

        // Time Comparisons
        double timeDifference(tm*, tm*);
        int daysDifference(tm*, tm*);
        bool withinDates(tm*, tm*, tm*);

        // Date normalisation and standardisation
        tm normaliseDate(const tm*);
        tm makeSafeDate(const tm*);

        // Academic Date Info
        tm getAcademicStart(const tm *_someDate);
        int getAcademicWeek(const tm*);
        tm getWeekStart(const tm*);
        tm getWeekStart(int, int);

        bool testDateFunctions();
        std::string getTimeString(const tm&);
    }
}

#endif //TIMETABLINGAPP_TIMETABLEAPI_H
