//
// Created by cew05 on 13/04/2025.
//

#ifndef TIMETABLINGAPP_CONSOLEAPPLICATION_H
#define TIMETABLINGAPP_CONSOLEAPPLICATION_H

#include <string>
#include <unordered_map>
#include <memory>

#include "TimetableAPI.h"

// Command Results
using Args = std::vector<std::string>;
enum cmdResult : int {
    CMD_OK, CMD_FAIL, CMD_WARN, CMD_ADVISE
};
using consoleCmdPtr = cmdResult (*)(const Args&);

class ConsoleApplication {
    public:
        // Primary command parsing
        static cmdResult exec();
        static cmdResult parseCommand(const Args& _args);
        static cmdResult cmdHelp(const Args& _pageNum);

        // Time
        static cmdResult cmdDateInfo(const Args&);

        // User Account self-management
        static cmdResult cmdAttemptLogin(const Args& _id);
        static cmdResult cmdLogout(const Args&);
        static cmdResult cmdUpdatePassword(const Args& _newpass);

        // Timetable Functionality
        static cmdResult cmdTimetable(const Args& _filter);
        static cmdResult cmdExportTimetable(const Args &);

        // Admin Management Core
        static cmdResult cmdRegister(const Args& _args);
        static cmdResult cmdCreate(const Args& _args);

    private:
        static Args cleanInput(const std::string& _iStr);
        static cmdResult checkPermissions();

        static cmdResult registerStudent(const Args& _args);
        static cmdResult registerStaff(const Args& _args);

        static std::string lastErrMsg;
        static std::unique_ptr<Timetabling::Accounts::User> currentUser;
        static std::unordered_map<std::string, consoleCmdPtr> commandNameMap;
};


#endif //TIMETABLINGAPP_CONSOLEAPPLICATION_H
