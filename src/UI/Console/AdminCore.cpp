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

cmdResult ConsoleApplication::cmdRegister(const Args& _args)
{
//    cmdResult res = checkPermissions();
//    if (res != CMD_OK) return res;

    if (_args.empty())
    {
        lastErrMsg = "missing required argument <accountType>";
        return CMD_FAIL;
    }

    // Retrieve account type from first argument
    std::string accType = _args.front();
    Args args = _args;
    args.erase(args.begin(), args.begin()+1);

    if (accType == "Student") return registerStudent(args);
    else if (accType == "Staff") return registerStaff(args);

    // Unrecognised Account Type
    lastErrMsg = "Unrecognised account type <" + accType + ">. Please use either <Student> or <Staff>";
    return CMD_FAIL;
}

cmdResult ConsoleApplication::cmdCreate(const Args& _args)
{


    return CMD_OK;
}