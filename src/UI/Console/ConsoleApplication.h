//
// Created by cew05 on 13/04/2025.
//

#ifndef TIMETABLINGAPP_CONSOLEAPPLICATION_H
#define TIMETABLINGAPP_CONSOLEAPPLICATION_H

#include <string>
#include <unordered_map>
#include <memory>

#include "TimetableAPI.h"

using consoleCmdPtr = int (*)(const std::string&);

class ConsoleApplication {
    public:
        // Primary command parsing
        static int exec();
        static int parseCommand(const std::string& _iStr);
        static int cmdHelp(const std::string&);

        // Time
        static int cmdDateInfo(const std::string&);

        // User Account self-management
        static int cmdAttemptLogin(const std::string &_id);
        static int cmdLogout(const std::string&);
        static int cmdUpdatePassword(const std::string& _newpass);

        // Timetable Functionality
        static int cmdTimetable(const std::string& _filter);
        static int cmdExportTimetable(const std::string& _filter);

        // Admin Management Core
        static int cmdRegister(const std::string& _cmd);
        static int cmdCreate(const std::string& _cmd);

    private:
        static int checkPermissions();

        static int registerStudent(const std::string& _cmd);
        static int registerStaff(const std::string& _cmd);

        static std::string lastErrMsg;
        static std::unique_ptr<Timetabling::Accounts::User> currentUser;
        static std::unordered_map<std::string, consoleCmdPtr> commandNameMap;
};


#endif //TIMETABLINGAPP_CONSOLEAPPLICATION_H
