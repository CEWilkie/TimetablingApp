//
// Created by cew05 on 13/04/2025.
//

#include "ConsoleApplication.h"

#include "TimetableAPI.h"
#include <iostream>

using namespace Timetabling;

std::string ConsoleApplication::lastErrMsg = "No Error";
std::unique_ptr<Accounts::User> ConsoleApplication::currentUser = std::unique_ptr<Accounts::User>();

cmdResult ConsoleApplication::exec()
{
    using namespace Timetabling::Accounts;
    std::string inputStr {"/help"};

    while (inputStr != "/exit")
    {
        int res = parseCommand(cleanInput(inputStr));
        switch (res) {
            case CMD_FAIL:
                printf("Error executing function: %s. Cause: %s", inputStr.c_str(), lastErrMsg.c_str());
                break;

            case CMD_ADVISE:
                printf("To get help about commands, run /help");
                break;

            case CMD_WARN:
                printf("Warning whilst executing function: %s. Function argument(s) ignored as: %s",
                       inputStr.c_str(), lastErrMsg.c_str());
                break;

            default:
                break;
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

        // Retrieve and clean input command
        std::printf("\n\n[%s]   .", consoleID.c_str());
        std::getline(std::cin, inputStr);
    }
}

/*
 * Command Mapping
 */

std::unordered_map<std::string, consoleCmdPtr> ConsoleApplication::commandNameMap = std::unordered_map<std::string, consoleCmdPtr>(
        {
                {"help",            cmdHelp},

                // User Account Self-Management
                {"date",            cmdDateInfo},
                {"login",           cmdAttemptLogin},
                {"logout",          cmdLogout},
                {"changePass",      cmdUpdatePassword},

                // Timetable functionality
                {"timetable",       cmdTimetable},
                {"exportTimetable", cmdExportTimetable},

                // Admin Management Core
                {"register",        cmdRegister},
                {"create",          cmdCreate}
        });

/*
 * Parse Command Input
 */

Args ConsoleApplication::cleanInput(const std::string &_iStr)
{
    // Remove whitespace
    std::string iStr = _iStr;
    auto strEnd = std::unique(iStr.begin(), iStr.end(), [](char a, const char b){
        return ::isspace(a) && ::isspace(b);
    });
    iStr = std::string(iStr.begin(), strEnd);

    // Split again into individual args in list
    std::string argStr;
    Args args {};

    size_t pos;
    bool pushStr = true;
    while ((pos = iStr.find(' ')) != std::string::npos)
    {
        argStr += iStr.substr(0, pos);
        if (argStr.starts_with('\'') && (argStr.length() == 1 || !argStr.ends_with('\'')))
        {
            for (pos = pos+1; pos < iStr.length(); pos++)
            {
                argStr += iStr[pos];
                if (iStr[pos] == '\'') break;
            }
            pos++;
        }

        iStr.erase(0, pos+1);
        args.push_back(argStr);
        argStr = "";
    }

    // Last string
    if (!iStr.empty()) args.push_back(iStr);

    return args;
}

cmdResult ConsoleApplication::parseCommand(const Args& _args)
{
    // Get Command
    if (_args.empty() || _args.front().empty()) return CMD_ADVISE;
    std::string commandName = _args.front();

    // Improper function start formatting
    if (commandName[0] != '/')
    {
        lastErrMsg = "Commands must start with a '/' character";
        return CMD_WARN;
    }
    commandName.erase(0, 1);

    // Ensure command is recognised
    if (!commandNameMap.contains(commandName))
    {
        lastErrMsg = "No Such Command: <" + commandName + '>';
        return CMD_WARN;
    }

    // drop command name from remainder of command arguments to parse
    Args args = _args;
    args.erase(args.begin(), args.begin()+1);

    return commandNameMap.at(commandName)(args);
}

/*
 * Help
 */

cmdResult ConsoleApplication::cmdHelp(const Args& _pageNum)
{
    // Retrieve Page Num
    int pageNum = 1;
    try { if (!_pageNum.empty()) pageNum = std::stoi(_pageNum.front()); }
    catch (std::invalid_argument& ia)
    {
        lastErrMsg = "Invalid Page Number. Will proceed with the default option 1.";
        return CMD_WARN;
    }

    printf(": Help Manual - Page: %d\n", pageNum);
    printf("Below is some help on the formatting of functions you may use. argument names are enclosed "
           "within < > symbols. Optional arguments are enclosed within [ ] symbols. Situations where alternative "
           "arguments may be used depending upon initial arguments are denoted by { } symbols.\n");

    switch (pageNum) {
        case 1:
            printf(": /help [<pagenum>]\n\tThis will access other pages of the manual.\n");
            printf(": /date\n\tThis will provide information about the current date.\n");
            printf(": /login <num>\n\tAttempt Student Login\n");
            printf(": /login <staffID>\n\tAttempt Staff Login\n");
            printf(": /logout\n\tThis will log out the current user.\n");
            printf(": /changePass <newPassword>\n\tThis will update your current password to the new one provided");
            printf(": /timetable [<filterName>:<filterValue>] ...\n\tThis will produce a view of the timetable "
                   "using the provided filters. You may apply as many filters as desired.\n");
            printf(": /exportTimetable\n\tThis will export the most recently created Timetable view\n");
            break;

        case 2:
            if (checkPermissions() != 0) return CMD_FAIL;
            printf(": /register <accountType> '<accountOwner>' {<studentType> | <username>} [<initialPassword>]"
                   "\n\tThis will register a new account. The arguments provided will depend upon the type of account."
                   " Ensure that the account owner is enclosed within single quotation marks.");
            break;

        default:
            printf(": Seems this page is empty...");
    }

    printf(": End of Help Manual - Page %d", pageNum);
    return CMD_OK;
}
