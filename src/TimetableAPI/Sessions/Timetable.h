//
// Created by cew05 on 08/04/2025.
//

#ifndef TIMETABLINGAPP_TIMETABLE_H
#define TIMETABLINGAPP_TIMETABLE_H

#include "TimetableAPI.h"

namespace Timetabling::Timetable {

    class Timetable {
        public:
            explicit Timetable(const Sessions::Sessions& _sessions);
            Timetable(int _week, int _year, const Sessions::Sessions& _allSessions);

            // Load sessions for week
            void loadWeeklySessions();
            Sessions::Sessions getWeekSessions();

            // Managing Timetable view
            void setWeek(int _week);
            void setYear(int _year);
            int getWeek();
            int getYear();
            QDateTime getWeekStart();

        private:
            Sessions::Sessions weekSessions;
            Sessions::Sessions allSessions;

            int academicWeek {0};
            int academicYear {2024};
    };



}


#endif //TIMETABLINGAPP_TIMETABLE_H
