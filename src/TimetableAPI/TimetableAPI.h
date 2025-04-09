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
}

#endif //TIMETABLINGAPP_TIMETABLEAPI_H
