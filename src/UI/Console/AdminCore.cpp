//
// Created by cew05 on 14/04/2025.
//

#include "ConsoleApplication.h"

/*
 * Admin Management Core
 */

using namespace Timetabling;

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

cmdResult ConsoleApplication::cmdRegister(const std::string& _cmd)
{
//    cmdResult res = checkPermissions();
//    if (res != CMD_OK) return res;

    if (_cmd.empty())
    {
        lastErrMsg = "missing required argument <Account Type>";
        return CMD_FAIL;
    }

    size_t pos = _cmd.find(' ');
    std::string accType = _cmd.substr(0, pos);
    std::string cmd = _cmd.substr(pos+1);

    if (accType == "Student") return registerStudent(cmd);
    else if (accType == "Staff") return registerStaff(cmd);

    // Unrecognised Account Type
    lastErrMsg = "Unrecognised account type <" + accType + ">. Please use either <Student> or <Staff>";
    return CMD_FAIL;
}

cmdResult parseAccountOwner(const std::string& _cmd, std::string& _owner)
{
    size_t start = _cmd.find("'");
    size_t end = _cmd.find_last_of("'");

    if (start == end) return CMD_FAIL;

    _owner = _cmd.substr(start + 1, end-start - 1);
    return CMD_OK;
}

cmdResult ConsoleApplication::registerStudent(const std::string &_cmd)
{
    using namespace Accounts;

    // Retrieve Account Owner
    std::string owner;
    if (parseAccountOwner(_cmd, owner) != 0)
    {
        lastErrMsg = "Failed to parse Account Owner. Ensure account owner name is enclosed within ' characters";
        return CMD_FAIL;
    }

    // Remove account owner arg
    size_t pos = _cmd.find_last_of("'");
    if (pos+3 > _cmd.size())
    {
        lastErrMsg = "Unsuitable argument format, expected: <studentType>";
        return CMD_FAIL;
    }
    std::string cmd = _cmd.substr(pos+3, std::string::npos);

    // Retrieve Student Type
    char type = cmd[0];

    printf(": %s [%c]", owner.c_str(), _cmd[pos+2]);

//    StudentPtr student = createStudent(type, owner);
//    if (student == nullptr)
//    {
//        lastErrMsg =
//        return -1;
//    }

    return CMD_OK;
}

cmdResult ConsoleApplication::registerStaff(const std::string &_cmd)
{
    return CMD_OK;
}

cmdResult ConsoleApplication::cmdCreate(const std::string& _cmd)
{


    return CMD_OK;
}