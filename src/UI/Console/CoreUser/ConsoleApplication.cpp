//
// Created by cew05 on 13/04/2025.
//

#include "../ConsoleApplication.h"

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
        int res = executeCommand(parseInput(inputStr));
        switch (res) {
            case CMD_FAIL:
                printf("\nError executing function: %s. Cause: %s", inputStr.c_str(), lastErrMsg.c_str());
                lastErrMsg = "";
                break;

            case CMD_ADVISE:
                printf("To get help about commands, run /help");
                break;

            case CMD_WARN:
                printf("\nWarning whilst executing function: %s. Function argument(s) ignored as: %s",
                       inputStr.c_str(), lastErrMsg.c_str());
                lastErrMsg = "";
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
        inputStr = "";
        std::printf("\n\n[%s]   .", consoleID.c_str());
        std::getline(std::cin, inputStr);
    }

    return CMD_OK;
}

/*
 * Command Mapping
 */

std::unordered_map<std::string, consoleCmdPtr> ConsoleApplication::commandNameMap = std::unordered_map<std::string, consoleCmdPtr>(
        {
                {"help",            cmdHelp},
                {"date",            cmdDateInfo},

                // User Account Self-Management
                {"login",           cmdAttemptLogin},
                {"logout",          cmdLogout},
                {"changePass",      cmdUpdatePassword},

                // Timetable functionality
                {"timetable",       cmdTimetable},

                // Admin Management Core
                {"register",        cmdRegister},
                {"create",          cmdCreate},
                {"remove",          cmdRemove},
                {"info",            cmdInfoAll},

                // Student Management
                {"group",           cmdGroup},
                {"module",          cmdModule},

                // Session Management
                {"session",         cmdSession},
                {"conflict",        cmdConflict}
        });

/*
 * Parse Command Input
 */

Args ConsoleApplication::parseInput(const std::string &_iStr)
{
    // Remove whitespace
    std::string iStr = _iStr;

    // Split again into individual args in list
    std::string argStr;
    Args args {};

    bool canPush = true;
    for (int c = 0; c < iStr.length(); c++)
    {
        // Typically add string argument after a space or end of input is reached
        if (isspace(iStr[c]))
        {
            // Allow space only if between two strings inside merge string
            if (!argStr.empty() && argStr.back() != ' ' && !canPush)
            {
               argStr += iStr[c];
            }

            if (!argStr.empty() && canPush)
            {
                args.push_back(argStr);
                argStr = "";
            }
            continue;
        }

        // Starts combining strings with spaces between
        else if (iStr[c] == '\'') canPush = !canPush;

        // Standard char, add to current argStr
        else argStr += iStr[c];
    }

    // Ensure last argStr is added
    if (!argStr.empty()) args.push_back(argStr);

    // Remove remaining leading/trailing whitespace
    for (std::string& arg : args)
    {
        if (arg.starts_with(' '))
            arg = arg.substr(1, std::string::npos);
        if (arg.ends_with(' '))
            arg = arg.substr(0, arg.length()-1);
    }

    return args;
}

cmdResult ConsoleApplication::isNumerical(const std::string &_iStr, const std::string &_argName)
{
    try { std::stoi(_iStr); }
    catch (std::invalid_argument& ia)
    {
        lastErrMsg = formatStr("Expected argument <{}> value (%s) is not numerical", _argName, _iStr);
        return CMD_FAIL;
    }

    return CMD_OK;
}

cmdResult ConsoleApplication::executeCommand(const Args& _args)
{
    lastErrMsg = "";

    // Get Command name
    if (hasArgument(_args, "command", 0) != CMD_OK)
        return CMD_ADVISE;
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

cmdResult ConsoleApplication::hasArgument(const Args &_args, const std::string &_argumentName, int _index = 0)
{
    if (_index < 0) return CMD_OK;

    if (_args.size() <= _index || _args[_index].empty())
    {
        lastErrMsg = formatStr("Missing required argument <{}>", _argumentName);
        return CMD_FAIL;
    }

    return CMD_OK;
}

cmdResult ConsoleApplication::checkPermissions()
{
    if (currentUser == nullptr)
    {
        lastErrMsg = "You must log in first";
        return CMD_WARN;
    }

    if (currentUser->userType() != Accounts::User::Type::admin)
    {
        lastErrMsg = "Administrator priviledges are required for this command";
        return CMD_WARN;
    }

    return CMD_OK;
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
            printf(": /exit\n\tThis will exit the Timetable interface.\n");
            printf(": /help [<pagenum>]\n\tThis will access other pages of the manual.\n");
            printf(": /date\n\tThis will provide information about the current date.\n");
            printf(": /login <num>\n\tAttempt Student Login.\n");
            printf(": /login <staffID>\n\tAttempt Staff Login.\n");
            printf(": /logout\n\tThis will log out the current user.\n");
            printf(": /changePass <newPassword>\n\tThis will update your current password to the new one provided.\n");
            printf(": /timetable view\n\tThis will produce a view of the timetable for the current week and filters.\n");
            printf(": /timetable export\n\tThis will export the Timetable to a CSV.\n");
            printf(": /timetable filter add <filterObject> <objectID>\n\tThis will remove all objects of the given"
                   " id from the current timetable view.\n");
            printf(": /timetable filter clear\n\tThis will clear all applied filters from the Timetable.\n");
            printf(": /timetable week [<academicWeekNum> <academicYear>]\n\tThis will set the current timetable week. "
                   "Providing no week argument will revert the timetable to the current academic week.");
            break;

        case 2:
            if (checkPermissions() != 0) return CMD_FAIL;
            printf(": /register <accountType> '<accountOwner>' {<studentType> | <username>} [<initialPassword>]"
                   "\n\tThis will register a new account. The arguments provided will depend upon the type of account."
                   " Ensure that the account owner is enclosed within single quotation marks.\n");
            printf(": /create <objectType> <objectName>"
                   "\n\tThis will register a new Module, Group or Session Type. These simple records require only 1 "
                   "additional argument - being a suitable unique name.\n");
            printf(": /create Room <buildingName> <roomNum> [<capacity>]\n\tThis is another create command "
                   "but rooms will use additional arguments.\n");
            printf(": /remove <objectName> <idNum>\n\tThis will remove the record of the given object type using "
                   "the specified id.\n");
            printf(": /info <objectName> [<mode> {<maxDisplay> | <id>}]\n\tThis will display the information of "
                   "all records for the given object type. Mode may be either <id> or <limit>, used to impose either a "
                   "id restriction or max display limit.\n");
            break;

        case 3:
            if (checkPermissions() != 0) return CMD_FAIL;
            printf(": /group <groupID> <mode> <objName> <objID>\n\tThis will add/remove (specified by <mode>) "
                   "either a Student or Module (specified by <objName>, id by <objID>) to the group specified by <groupID>.\n");
            printf(": /module <moduleID> <mode> <objName> <objID>\n\tThis will add/remove (specified by <mode>) "
                   "a Staff (specified by <mode>, id by <objID>) to the module specified by <moduleID>.\n");
            printf(": /session create <moduleID> <groupID> <staffID> <sessionTypeID> <roomID> <startTime> <duration>\n\t"
                   "This will create a new session using the specified information, and will prompt to confirm creation.\n");
            printf(": /session settime <sessionID> <newTime>\n\tThis will update the start date + time of the"
                   " given session.\n");
            printf(": /session remove <sessionID>\n\tThis will remove the session with the given ID.\n");
            printf(": /conflict\n\tThis will find all conflicts between sessions for Students and Staff.\n");
            break;

        default:
            printf(": Seems this page is empty...");
    }

    printf(": End of Help Manual - Page %d", pageNum);
    return CMD_OK;
}