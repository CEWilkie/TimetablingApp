//
// Created by cew05 on 05/04/2025.
//

#ifndef TIMETABLINGAPP_TIMETABLEAPI_H
#define TIMETABLINGAPP_TIMETABLEAPI_H

#include "SQLiteInterface.h"

#include "Accounts/apiAccounts.h"
#include "Accounts/User.h"

#include "Modules/apiModules.h"
#include "Modules/Module.h"

#include "Groups/apiGroups.h"
#include "Groups/Group.h"

#include "Sessions/apiSessions.h"
#include "Sessions/Session.h"

#include "Sessions/Timetable.h"

#include "Time/apiTime.h"

#include <format>

namespace Timetabling
{
    using namespace SQLiteInterface;

    // Unpack args into each string {}
    template<typename ...Args>
    inline std::string formatStr(const std::string& fmt, Args... args) {
        return std::vformat(fmt, std::make_format_args(args...));
    }

    inline std::string dataBase = timetable;

    namespace Test {
        bool testDateFunctions();
        bool testModuleFunctions();
        bool testGroupsFunctions();
    }

    /*
     * For an unknown reason at this time, Timetable cannot go into a separate .h file as with every other namespace
     * declaration, as it results in class Timetable becoming an incomplete Type.
     */

    namespace Timetable {
        class Timetable {
            public:
                explicit Timetable(const Sessions::Sessions& _sessions);
                Timetable(int _week, int _year, const Sessions::Sessions& _allSessions);

                // Load sessions for week
                void loadWeeklySessions();
                Sessions::Sessions getWeekSessions();

                // Managing Timetable view
                void setWeek(int _week);
                void incWeek(int _inc);
                void setYear(int _year);
                void incYear(int _inc);
                int getWeek();
                int getYear();
                QDateTime getWeekStart();

            protected:
                Sessions::Sessions weekSessions;
                Sessions::Sessions allSessions;

                int academicWeek {0};
                int academicYear {2024};
        };
    }
}

#endif //TIMETABLINGAPP_TIMETABLEAPI_H
