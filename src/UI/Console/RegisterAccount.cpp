//
// Created by cew05 on 14/04/2025.
//

#include "ConsoleApplication.h"

using namespace Timetabling::Accounts;

std::string cleanName(const std::string& _name)
{
    std::string cleanName = _name;

    cleanName = cleanName.substr(1, cleanName.length() - 2);

    if (cleanName.starts_with(' '))
        cleanName = cleanName.substr(1, std::string::npos);
    if (cleanName.ends_with(' '))
        cleanName = cleanName.substr(0, cleanName.length() - 1);

    return cleanName;
}

cmdResult ConsoleApplication::registerStudent(const Args& _args)
{
    // Ensure account owner provided
    if (_args.empty() || _args.front().empty())
    {
        lastErrMsg = "missing required argument <accountOwner>";
        return CMD_FAIL;
    }
    std::string owner = cleanName(_args.front());

    // Retrieve Student Type
    if (_args.size() < 2 || _args[1].empty())
    {
        lastErrMsg = "missing required argument <studentType>";
        return CMD_FAIL;
    }
    char type = _args[1][0];

    // Create new student from info
    StudentPtr student = createStudent(type, owner);
    if (student == nullptr) return CMD_FAIL;

    // If optional password argument provided, update password
    if (_args.size() > 2 && !_args[2].empty())
    {
        student->setPassword(_args[2]);
        student->pushUpdate();
    }

    printf("Student %s has been Registered!", owner.c_str());
    return CMD_OK;
}

cmdResult ConsoleApplication::registerStaff(const Args& _args)
{
    for (auto arg : _args) printf("[%s]", arg.c_str());

    // Ensure account owner provided
    if (_args.empty() || _args.front().empty())
    {
        lastErrMsg = "missing required argument <accountOwner>";
        return CMD_FAIL;
    }
    std::string owner = cleanName(_args.front());

    // Ensure username provided
    if (_args.size() < 2 || _args[1].empty())
    {
        lastErrMsg = "Expected argument <username>";
        return CMD_FAIL;
    }
    std::string username = _args[1];

    // Ensure username is unique
    if (getStaff(username) != nullptr)
    {
        lastErrMsg = "Username has already been taken, please choose an alternative name";
        return CMD_FAIL;
    }

    StaffPtr staff = createStaff(username, owner);
    if (staff == nullptr) return CMD_FAIL;

    // If optional password argument provided, update password
    if (_args.size() > 2 && !_args[2].empty())
    {
        staff->setPassword(_args[2]);
        staff->pushUpdate();
    }

    printf("Staff Member %s has been registered!", owner.c_str());
    return CMD_OK;
}