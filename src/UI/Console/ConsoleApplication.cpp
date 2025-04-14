//
// Created by cew05 on 13/04/2025.
//

#include "ConsoleApplication.h"

#include "TimetableAPI.h"
#include <iostream>

using namespace Timetabling;

std::string ConsoleApplication::lastErrMsg = "No Error";
std::unique_ptr<Accounts::User> ConsoleApplication::currentUser = std::unique_ptr<Accounts::User>();

int ConsoleApplication::exec()
{
    using namespace Timetabling::Accounts;
    std::string inputStr {"/help"};

    while (inputStr != "/exit")
    {
        int res = parseCommand(inputStr);
        if (res != 0) {
            printf("Error executing function: %s. Cause: %s", inputStr.c_str(), lastErrMsg.c_str());
        }

        std::string consoleID = "_";
        if (currentUser != nullptr && (currentUser->userType() == User::Type::staff ||
        currentUser->userType() == User::Type::admin)) {
            auto* s = (Staff*)currentUser.get();
            consoleID = s->userName();
        }
        else if (currentUser != nullptr)
        {
            auto* s = (Student*)currentUser.get();
            consoleID = s->idStr();
        }
        // sorry what why is that working now

        std::printf("\n\n[%s]   .", consoleID.c_str());
        std::getline(std::cin, inputStr);
    }
}

/*
 * Command Mapping
 */

std::unordered_map<std::string, consoleCmdPtr> ConsoleApplication::commandNameMap = std::unordered_map<std::string, consoleCmdPtr>({
    {"help",  cmdHelp},

    // User Account Self-Management
    {"date",  cmdDateInfo},
    {"login", cmdAttemptLogin},
    {"logout", cmdLogout},
    {"changePass", cmdUpdatePassword},

    // Timetable functionality
    {"timetable", cmdTimetable},
    {"exportTimetable", cmdExportTimetable},

    // Admin Management Core
    {"register", cmdRegister},
    {"create", cmdCreate}
});

/*
 * Parse Command Input
 */

int ConsoleApplication::parseCommand(const std::string &_iStr)
{
    // Improper function start formatting
    if (_iStr.empty() || _iStr[0] != '/')
    {
        lastErrMsg = "Commands must start with a '/' character";
        return -1;
    }

    // Get first command in string, split by ' ' and drop /
    size_t pos = _iStr.find(' ');
    std::string commandName = _iStr.substr(1, pos-1);

    if (!commandNameMap.contains(commandName))
    {
        lastErrMsg = "No Such Command: <" + commandName + '>';
        return -1;
    }

    // drop command name from remainder of command to parse
    std::string cmd;
    cmd = (pos == std::string::npos) ? "" : _iStr.substr(pos+1);
    return commandNameMap.at(commandName)(cmd);
}

/*
 * Help
 */

int ConsoleApplication::cmdHelp(const std::string& _pageNum)
{
    // Retrieve Page Num
    int pageNum = 1;
    try { if (!_pageNum.empty()) pageNum = std::stoi(_pageNum); }
    catch (std::invalid_argument& ia)
    {
        lastErrMsg = "Invalid Page Number (ranges 1 - )";
        return -1;
    }

    printf(": Help Manual - Page: %d of 2\n", pageNum);
    printf("Below is some help on the formatting of functions you may use. argument names are enclosed "
           "within < > symbols. Optional arguments are enclosed within [ ] symbols\n");

    switch (pageNum) {
        case 1:
            printf(": /help [<pagenum>]\n\tThis will access other pages of the manual.\n");
            printf(": /date\n\tThis will provide information about the current date.\n");
            printf(": /login <num>\n\tAttempt Student Login\n");
            printf(": /login <staffID>\n\tAttempt Staff Login\n");
            printf(": /logout\n\tThis will log out the current user.\n");
            printf(": /timetable [<filterName>:<filterValue>] ...\n\tThis will produce a view of the timetable "
                   "using the provided filters. You may apply as many filters as desired.\n");
            printf(": /exportTimetable\n\tThis will export the most recently created Timetable view\n");
            break;

        case 2:
            if (checkPermissions() != 0) return -1;
            printf(": /register <accountType> <accountOwner>\n\tThis will begin the registration of a new account. The subsequent "
                   "required arguments will then depend upon the provided account type:\n"
                   "\t/register Student <accountOwner> <studentType> [<initialPassword>]\n"
                   "\t/register Staff <accountOwner> <username> [<initialPassword>]");
            break;

        default:
            printf(": Seems this page is empty...");
    }

    printf(": End of Help Manual - Page %d", pageNum);
    return 0;
}
