//
// Created by cew05 on 14/04/2025.
//

#include "../ConsoleApplication.h"

#include "PrintFunction.h"

/*
 * Admin Management Core
 */

using namespace Timetabling;

cmdResult ConsoleApplication::cmdRegister(const Args& _args)
{
//    cmdResult res = checkPermissions();
//    if (res != CMD_OK) return res;

    if (hasArgument(_args, "accountType", 0) != CMD_OK) return CMD_FAIL;

    // Retrieve account type from first argument
    const std::string& accType = _args.front();
    Args args = _args;
    args.erase(args.begin(), args.begin()+1);

    if (accType == "Student") return registerStudent(args);
    else if (accType == "Staff") return registerStaff(args);
    else if (accType == "Admin") return registerAdmin(args);

    // Unrecognised Account Type
    lastErrMsg = "Unrecognised account type <" + accType + ">. Please use one of <Student>, <Staff>, <Admin>";
    return CMD_FAIL;
}

cmdResult ConsoleApplication::cmdCreate(const Args& _args)
{
//    cmdResult res = checkPermissions();
//    if (res != CMD_OK) return res;

    if (hasArgument(_args, "objectName", 0) != CMD_OK) return CMD_FAIL;

    // Retrieve objName type from first argument
    const std::string& objName = _args.front();
    Args args = _args;
    args.erase(args.begin(), args.begin()+1);

    if (objName == "Module") return createModule(args);
    else if (objName == "StudentGroup") return createGroup(args);
    else if (objName == "SessionType") return createSessionType(args);
    else if (objName == "Room") return createRoom(args);

    // Unrecognised objName
    lastErrMsg = "Unrecognised object name <" + objName + ">. Please use <Module>,  <StudentGroup>, <SessionType> or <Room>";
    return CMD_FAIL;
}

cmdResult ConsoleApplication::cmdRemove(const Args &_args)
{
//    cmdResult res = checkPermissions();
//    if (res != CMD_OK) return res;

    // Require arguments
    if (hasArgument(_args, "objectName", 0) != CMD_OK) return CMD_FAIL;
    if (hasArgument(_args, "objectID", 1) != CMD_OK) return CMD_FAIL;

    std::string objName = _args[0];
    std::string objID = _args[1];

    if (isNumerical(objID, "objectID") != CMD_OK) return CMD_FAIL;
    int id = std::stoi(objID);

    if (objName == "Student")
    {
        Accounts::StudentPtr student = Accounts::removeStudent(id);
        if (student == nullptr) return CMD_FAIL;

        printf("Student %s, id %s, has been removed", student->accountOwner().c_str(), student->idStr().c_str());
    }
    else if (objName == "Staff")
    {
        Accounts::StaffPtr staff = Accounts::removeStaff(id);
        if (staff == nullptr) return CMD_FAIL;

        printf("Staff %s, id %d, has been removed", staff->accountOwner().c_str(), staff->id());
    }
    else if (objName == "Module")
    {
        Modules::ModulePtr module = Modules::removeModule(id);
        if (module == nullptr) return CMD_FAIL;

        printf("Module %s, id %d, has been removed", module->name().c_str(), module->id());
    }
    else if (objName == "Group")
    {
        Groups::GroupPtr group = Groups::removeGroup(id);
        if (group == nullptr) return CMD_FAIL;

        printf("Group %s, id %d, has been removed", group->name().c_str(), group->id());
    }
    else if (objName == "SessionType")
    {
        Sessions::RecordPtr sessionType = Sessions::removeSessionType(id);
        if (sessionType == nullptr) return CMD_FAIL;

        printf("SessionType %s, id %d, has been removed", sessionType->Get("name").c_str(),
               std::stoi(sessionType->Get("id")));
    }
    else if (objName == "Room")
    {
        Sessions::RoomPtr room = Sessions::removeRoom(id);
        if (room == nullptr) return CMD_FAIL;

        printf("Room %s, id %d, has been removed", room->roomStr().c_str(), room->id());
    }
    else
    {
        lastErrMsg = "Argument objName must be one of <Student> <Staff> <Module> <Group> <SessionType> <Room>";
        return CMD_FAIL;
    }

    return CMD_OK;
}

cmdResult ConsoleApplication::cmdInfoAll(const Args &_args)
{

//    cmdResult res = checkPermissions();
//    if (res != CMD_OK) return res;

    // Optional arguments
    int maxDisplay = -1;
    int id = -1;
    cmdResult err = CMD_OK;

    // Require arguments
    if (hasArgument(_args, "objectName", 0) != CMD_OK) return CMD_FAIL;
    std::string objName = _args[0];

    // Optional arguments for mode (specific id or limited output)
    if (hasArgument(_args, "mode", 1) == CMD_OK)
    {
        cmdResult hasValueArg = hasArgument(_args, "value", 2);
        std::string mode = _args[1];
        if (mode != "limit" && mode != "id")
        {
            lastErrMsg = "Optional mode argument must be <limit> or <id>";
            err = CMD_WARN;
        }
        else if (hasValueArg == CMD_OK && isNumerical(_args[2], "value") == CMD_OK)
        {
            (mode == "limit" ? maxDisplay : id) = std::stoi(_args[2]);
            if ((mode == "limit" ? maxDisplay : id) <= 0)
            {
                lastErrMsg = "Optional value provided cannot be negative";
                err = CMD_WARN;
            }
        }
        else
        {
            lastErrMsg = "Optional int value not provided";
            err = CMD_WARN;
        }
    }

    if (maxDisplay == 0)
    {
        lastErrMsg = "Max Display must be a positive integer value";
        err = CMD_WARN;
    }

    if (objName == "Staff")
    {
        auto staff = getRecords(Accounts::getStaff, Accounts::getStaff, id);

        PrintFunction<Accounts::Staff> func = [](auto& _acc){
            printf("\nStaff Member: %s, id: %d\nAccount Owner: %s %s", _acc.userName().c_str(), _acc.id(),
                   _acc.accountOwner().c_str(), (_acc.admin() ? ", Admin User" : ""));
        };

        printRecordInfo(staff, func, maxDisplay);
    }
    else if (objName == "Student")
    {
        auto students = getRecords(Accounts::getStudent, Accounts::getStudents, id);

        PrintFunction<Accounts::Student> func = [](auto& _acc){
            printf("\nStudent: %s\nAccount Owner: %s", _acc.idStr().c_str(), _acc.accountOwner().c_str());
        };

        printRecordInfo(students, func, maxDisplay);
    }

    else if (objName == "Module")
    {
        auto modules = getRecords(Modules::getModule, Modules::getModules, id);

        PrintFunction<Modules::Module> func = [](auto& _module){
            auto staff = Modules::getModuleStaff(_module.id());
            auto groups = Groups::getModuleGroups(_module.id());

            printf("\nModule: %s, id: %d", _module.name().c_str(), _module.id());

            // Module Staff
            printf("\n %s", (staff.empty() ? "No Staff" : "Staff: "));
            for (auto s : staff)
            {
                printf("%s %s", s.accountOwner().c_str(), s.id() == staff.back().id() ? "" : ", ");
            }

            // Module Groups
            printf("\n %s", (groups.empty() ? "Not in any Group" : "In Groups: "));
            for (auto g : groups)
            {
                printf("%s %s", g.name().c_str(), g.id() == groups.back().id() ? "" : ", ");
            }
        };

        printRecordInfo(modules, func, maxDisplay);
    }
    else if (objName == "Group")
    {
        auto groups = getRecords(Groups::getGroup, Groups::getGroups, id);

        PrintFunction<Groups::Group> func = [](auto& group){
            Accounts::Students students = Groups::getGroupStudents(group.id());
            Modules::Modules modules = Modules::getGroupModules(group.id());

            printf("\nGroup: %s, id: %d", group.name().c_str(), group.id());

            // Group Students
            printf("\n %s", (students.empty() ? "No Students" : "Students: "));
            for (auto student : students)
            {
                printf("%s %s", student.idStr().c_str(), student.id() == students.back().id() ? "" : ", ");
            }

            // Group Modules
            printf("\n %s", (modules.empty() ? "No Modules" : "Modules: "));
            for (auto module : modules)
            {
                printf("%s %s", module.name().c_str(), module.id() == modules.back().id() ? "" : ", ");
            }
        };

        printRecordInfo(groups, func, maxDisplay);
    }
    else if (objName == "Room")
    {
        auto rooms = getRecords(Sessions::getRoom, Sessions::getRooms, id);

        PrintFunction<Sessions::Room> func = [](auto& _room){
            printf("\nRoom: %s, id: %d\nCapacity: %d", _room.roomStr().c_str(), _room.id(), _room.capacity());
        };

        printRecordInfo(rooms, func, maxDisplay);
    }
    else if (objName == "SessionType")
    {
        auto sessionTypes = getRecords(Sessions::getSessionType, Sessions::getSessionTypes, id);

        PrintFunction<Record> func = [](auto& _sessionType){
            printf("\nSessionType: %s, id: %d", _sessionType.Get("name").c_str(),
                   std::stoi(_sessionType.Get("id")));
        };

        printRecordInfo(sessionTypes, func, maxDisplay);
    }
    else
    {
        lastErrMsg = formatStr("No such object {}. Please use any of:\n"
                               "<Module> <Group> <Student> <Staff> <Room> <SessionType>", objName);
        return CMD_FAIL;
    }

    return err;
}
