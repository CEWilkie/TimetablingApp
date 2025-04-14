//
// Created by cew05 on 14/04/2025.
//

#include "ConsoleApplication.h"

/*
 * Admin Management Core
 */

using namespace Timetabling;

int ConsoleApplication::checkPermissions()
{
    if (currentUser == nullptr)
    {
        lastErrMsg = "You must log in first";
        return -1;
    }

    if (currentUser->userType() != Accounts::User::Type::admin)
    {
        lastErrMsg = "Administrator priviledges are required for this command";
        return -1;
    }

    return 0;
}

int ConsoleApplication::cmdRegister(const std::string& _cmd)
{
    if (_cmd.empty())
    {
        lastErrMsg = "missing arguments <Account Type>";
        return -1;
    }

    size_t pos = _cmd.find(' ');
    std::string accType = _cmd.substr(0, pos);
    std::string cmd = _cmd.substr(pos+1);

    if (accType == "Student") return registerStudent(cmd);
    else if (accType == "")

        return 0;
}

int ConsoleApplication::registerStudent(const std::string &_cmd)
{

}

int ConsoleApplication::registerStaff(const std::string &_cmd)
{

}

int ConsoleApplication::cmdCreate(const std::string& _cmd)
{


    return 0;
}