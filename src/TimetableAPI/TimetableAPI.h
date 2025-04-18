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
#include "Sessions/Room.h"

#include "Time/apiTime.h"

#include <format>

namespace Timetabling
{
    using namespace SQLiteInterface;

    // Unpack args into each string {}
    template<typename ...Args>
    inline std::string formatStr(const std::string& _str, Args... _args) {
        return std::vformat(_str, std::make_format_args(_args...));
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
        using FilterFunc = std::function<bool(Sessions::Session&)>;

        class Timetable {
            public:
                explicit Timetable(const Sessions::Sessions& _sessions);
                Timetable(int _week, int _year, const Sessions::Sessions& _allSessions);

                // Load sessions for week
                void setAllSessions(const Sessions::Sessions& _sessions);
                void loadWeeklySessions();
                Sessions::Sessions getWeekSessions();

                // Filtering Weekly Sessions
                void addFilter(const FilterFunc& _filter);
                void clearFilters();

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

                std::vector<FilterFunc> filters {};

                int academicWeek {0};
                int academicYear {2024};
        };
    }
}

#endif //TIMETABLINGAPP_TIMETABLEAPI_H
