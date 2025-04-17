//
// Created by cew05 on 14/04/2025.
//

#include "../ConsoleApplication.h"

using namespace Timetabling::Accounts;

cmdResult ConsoleApplication::registerStudent(const Args& _args)
{
    if (hasArgument(_args, "accountOwner", 0) != CMD_OK) return CMD_FAIL;
    std::string owner = _args.front();

    // Retrieve Student Type
    if (hasArgument(_args, "studentType", 1) != CMD_OK) return CMD_FAIL;
    char type = _args[1][0];

    // Create new student from info
    StudentPtr student = createStudent(type, owner);
    if (student == nullptr) return CMD_FAIL;
    printf("Student %s, id %s, has been Registered!", owner.c_str(), student->idStr().c_str());

    // If optional password argument provided, update password
    if (hasArgument(_args, "", 2) == CMD_OK)
    {
        if (!student->setPassword(_args[2]))
        {
            lastErrMsg = student->getError().second.c_str();
            return CMD_WARN;
        }
        student->PushUpdate();
        printf("\nStudent Password updated");
    }

    return CMD_OK;
}

cmdResult ConsoleApplication::registerStaff(const Args& _args)
{
    if (hasArgument(_args, "accountOwner", 0) != CMD_OK) return CMD_FAIL;
    std::string owner = _args.front();

    // Ensure username provided
    if (hasArgument(_args, "username", 1) != CMD_OK) return CMD_FAIL;
    std::string username = _args[1];

    // Ensure username is unique
    if (getStaff(username) != nullptr)
    {
        lastErrMsg = "Username has already been taken, please choose an alternative name";
        return CMD_FAIL;
    }

    StaffPtr staff = createStaff(username, owner);
    if (staff == nullptr) return CMD_FAIL;
    printf("Staff Member %s, id %d, has been registered!", owner.c_str(), staff->id());

    // If optional password argument provided, update password
    if (hasArgument(_args, "", 2) == CMD_OK)
    {
        if (!staff->setPassword(_args[2]))
        {
            lastErrMsg = staff->getError().second.c_str();
            return CMD_WARN;
        }
        staff->PushUpdate();
        printf("\nStaff password updated");
    }

    return CMD_OK;
}