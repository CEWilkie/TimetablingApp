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
        static cmdResult executeCommand(const Args& _args);
        static cmdResult cmdHelp(const Args& _pageNum);

        // Time
        static cmdResult cmdDateInfo(const Args&);

        // User Account self-management
        static cmdResult cmdAttemptLogin(const Args& _id);
        static cmdResult cmdLogout(const Args&);
        static cmdResult cmdUpdatePassword(const Args& _newpass);

        // Timetable Functionality
        static cmdResult cmdTimetable(const Args& _args);
        static cmdResult cmdSession(const Args& _args);
        static cmdResult cmdConflict(const Args& _args);

        // Admin Management Core
        static cmdResult cmdRegister(const Args& _args);
        static cmdResult cmdCreate(const Args& _args);
        static cmdResult cmdRemove(const Args& _args);
        static cmdResult cmdInfoAll(const Args& _args);

        // Student Management
        static cmdResult cmdGroup(const Args& _args);
        static cmdResult cmdModule(const Args& _args);

    private:
        // Command Utility
        static Args parseInput(const std::string& _iStr);
        static cmdResult isNumerical(const std::string &_iStr, const std::string &_argName);
        static cmdResult hasArgument(const Args& _args, const std::string& _argumentName, int _index);
        static cmdResult checkPermissions();

        // Register Accounts
        static cmdResult registerStudent(const Args& _args);
        static cmdResult registerStaff(const Args& _args);
        static cmdResult registerAdmin(const Args& _args);

        // Create Simple Structures
        static cmdResult createModule(const Args& _args);
        static cmdResult createGroup(const Args& _args);
        static cmdResult createSessionType(const Args& _args);
        static cmdResult createRoom(const Args& _args);

        // Timetable functionality
        static cmdResult ttblRefresh();
        static cmdResult ttblView(const Args &_args);
        static cmdResult ttblFilter(const Args &_args);
        static cmdResult ttblWeek(const Args& _args);
        static cmdResult ttblExport(const Args &);

        // Create Timetable Session
        static std::string lastErrMsg;
        static std::unique_ptr<Timetabling::Accounts::User> currentUser;
        static std::unordered_map<std::string, consoleCmdPtr> commandNameMap;
        static Timetabling::Timetable::Timetable timetable;

        // Session management
        static cmdResult createSession(const Args& _args);
        static cmdResult removeSession(const Args& _args);
        static cmdResult updateSession(const Args& _args);
};


#endif //TIMETABLINGAPP_CONSOLEAPPLICATION_H
