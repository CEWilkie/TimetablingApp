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
enum cmdResult : int {
    CMD_OK, CMD_FAIL, CMD_WARN, CMD_ADVISE
};
using consoleCmdPtr = cmdResult (*)(const std::string&);

class ConsoleApplication {
    public:
        // Primary command parsing
        static cmdResult exec();
        static cmdResult parseCommand(const std::string& _iStr);
        static cmdResult cmdHelp(const std::string&);

        // Time
        static cmdResult cmdDateInfo(const std::string&);

        // User Account self-management
        static cmdResult cmdAttemptLogin(const std::string &_id);
        static cmdResult cmdLogout(const std::string&);
        static cmdResult cmdUpdatePassword(const std::string& _newpass);

        // Timetable Functionality
        static cmdResult cmdTimetable(const std::string& _filter);
        static cmdResult cmdExportTimetable(const std::string &);

        // Admin Management Core
        static cmdResult cmdRegister(const std::string& _cmd);
        static cmdResult cmdCreate(const std::string& _cmd);

    private:
        static std::string cleanInput(const std::string& _iStr);
        static cmdResult checkPermissions();

        static cmdResult registerStudent(const std::string& _cmd);
        static cmdResult registerStaff(const std::string& _cmd);

        static std::string lastErrMsg;
        static std::unique_ptr<Timetabling::Accounts::User> currentUser;
        static std::unordered_map<std::string, consoleCmdPtr> commandNameMap;
};


#endif //TIMETABLINGAPP_CONSOLEAPPLICATION_H
