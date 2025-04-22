//
// Created by cew05 on 17/04/2025.
//

#include "../ConsoleApplication.h"

#include <iostream>

using namespace Timetabling;

cmdResult ConsoleApplication::cmdSession(const Args &_args)
{
    cmdResult res = checkPermissions();
    if (res != CMD_OK) return res;

    if (hasArgument(_args, "mode", 0) != CMD_OK) return CMD_FAIL;
    std::string mode = _args[0];
    Args args = _args;
    args.erase(args.begin(), args.begin()+1);

    if (mode != "remove" && mode != "create" && mode != "settime") {
        lastErrMsg = "Argument mode must be one of <remove>, <create>, <settime>";
        return CMD_FAIL;
    }

    // switch function depending on add or remove
    if (mode == "create") return createSession(args);
    if (mode == "remove") return removeSession(args);
    if (mode == "settime") return updateSession(args);

    return CMD_FAIL;
}


cmdResult ConsoleApplication::createSession(const Args &_args)
{
    // Ensure all arguments are present
    Args required = {"moduleID", "groupID", "staffID", "sessionTypeID", "roomID", "startTime", "duration"};
    for (int a = 0; a < required.size(); a++)
        if (hasArgument(_args, required[a], a) != CMD_OK) return CMD_FAIL;

    // Ensure numerical arguments are numerical
    for (int a = 0; a < 5; a++)
        if (isNumerical(_args[a], required[a]) != CMD_OK) return CMD_FAIL;

    // Ensure group has module
    // Will also ensure module + group exist
    int moduleID = std::stoi(_args[0]), groupID = std::stoi(_args[1]);
    Modules::ModulePtr module = Modules::getModule(moduleID);
    Groups::GroupPtr group = Groups::getGroup(groupID);
    Modules::Modules modules = Modules::getGroupModules(groupID);

    bool hasModule = std::any_of(modules.begin(), modules.end(), [&](auto& module){
        return module.id() == moduleID;
    });
    if (!hasModule){
        lastErrMsg = "Cannot create session as group " + _args[1] + " does not have module " + _args[0];
        return CMD_FAIL;
    }

    // Ensure staff exists and has module
    int staffID = std::stoi(_args[2]);
    auto moduleStaff = Modules::getModuleStaff(moduleID);
    if (!std::any_of(moduleStaff.begin(), moduleStaff.end(), [&](Accounts::Staff& _staff){
        return _staff.id() == staffID;
    })) {
        lastErrMsg = formatStr("Module {} does not have Staff Member {}, or Member Does not exist", module->name(), staffID);
        return CMD_FAIL;
    }

    Accounts::StaffPtr staff = Accounts::getStaff(staffID);
    if (staff == nullptr)
    {
        lastErrMsg = formatStr("Staff Member with id {} does not exist", staffID);
        return CMD_FAIL;
    }

    // Ensure sessionType exists
    int sessionTypeID = std::stoi(_args[3]);
    RecordPtr sessionType = Sessions::getSessionType(sessionTypeID);
    if (sessionType == nullptr) {
        lastErrMsg = "No sessionType has id " + _args[3];
        return CMD_FAIL;
    }

    // Ensure roomID exists
    int roomID = std::stoi(_args[4]);
    Sessions::RoomPtr room = Sessions::getRoom(roomID);
    if (room == nullptr) {
        lastErrMsg = "No room has id " + _args[4];
        return CMD_FAIL;
    }

    // parse startime and duration for formatting
    QDateTime startTime = Time::getDateTime(_args[5]);
    QTime duration = Time::getTime(_args[6]);

    // Session creation confirmation
    printf("Confirm creation of %s Session for group %s:\n"
           "| Module: %s\n| Staff: %s\n| Room: %s\n| StartTime: %s\n| Duration: %s\n",
           sessionType->Get("name").c_str(), group->name().c_str(), module->name().c_str(), staff->accountOwner().c_str(), room->roomStr().c_str(),
           Time::getDateTimeString(startTime).c_str(), Time::getTimeString(duration).c_str());
    printf("To confirm this session, enter 'Y': ");

    std::string confirmation;
    std::getline(std::cin, confirmation);

    if (confirmation != "Y")
    {
        lastErrMsg = "Cancelled session creation";
        return CMD_WARN;
    }

    Sessions::createSession(moduleID, groupID, staffID, sessionTypeID, roomID, startTime, duration);
    printf("Session Created");
    ttblRefresh();
    return CMD_OK;
}

cmdResult ConsoleApplication::removeSession(const Args &_args)
{
    if (hasArgument(_args, "sessionID", 0) != CMD_OK) return CMD_FAIL;
    if (isNumerical(_args[0], "sessionID") != CMD_OK) return CMD_FAIL;

    int sessionID = std::stoi(_args[0]);

    // Ensure session exists
    Sessions::SessionPtr session = Sessions::getSession(sessionID);
    if (session == nullptr) {
        lastErrMsg = "No session exists with id " + _args[0];
        return CMD_FAIL;
    }

    // Get session info
    auto groupName = session->group()->name();
    auto moduleName = session->module()->name();
    auto startTime = Time::getLongDateString(session->startTime().date())
            + " " + Time::getLongTimeString(session->startTime().time());

    printf("Confirm removal of session for Group %s, Module %s scheduled for %s.\n"
           "To confirm, enter 'Y': ",
           groupName.c_str(), moduleName.c_str(), startTime.c_str());

    std::string confirm;
    std::getline(std::cin, confirm);
    if (confirm != "Y") {
        lastErrMsg = "Session removal cancelled";
        return CMD_WARN;
    }

    printf("Session Removed!");
    Sessions::removeSession(sessionID);
    return CMD_OK;
}

cmdResult ConsoleApplication::updateSession(const Args &_args)
{
    if (hasArgument(_args, "sessionID", 0) != CMD_OK) return CMD_FAIL;
    if (isNumerical(_args[0], "sessionID") != CMD_OK) return CMD_FAIL;
    int sessionID = std::stoi(_args[0]);
    if (hasArgument(_args, "newTime", 1) != CMD_OK) return CMD_FAIL;

    QDateTime startTime = Time::getDateTime(_args[1]);
    auto session = Sessions::getSession(sessionID);

    printf("Altering Session:\n%s\nTo confirm new start time of %s, enter 'Y': ",
           session->getString().c_str(), Time::getDateTimeString(startTime).c_str());
    std::string confirm;
    std::getline(std::cin, confirm);

    if (confirm != "Y")
    {
        lastErrMsg = "Update of session cancelled";
        return CMD_WARN;
    }

    session->setStartTime(startTime);
    session->PushUpdate();
    printf("Session Updated");
    return CMD_OK;
}

cmdResult ConsoleApplication::cmdConflict(const Args &_args)
{
    cmdResult res = checkPermissions();
    if (res != CMD_OK) return res;

    Args conflicts {};

    // Retrieve Student Conflicts
    auto groups = Groups::getGroups();
    for (auto& group : groups)
    {
        auto sessions = Sessions::getGroupSessions(group.id());
        std::sort(sessions.begin(), sessions.end(), [](auto& _sessA, auto& _sessB){
            return _sessA.startTime() < _sessB.startTime();
        });

        // Check each pair of sessions to ensure the endTime of A does not pass the startTime of B
        for (int i = 0; i < int(sessions.size()) - 1; i++)
        {
            auto& first = sessions[i], last = sessions[i+1];
            QDateTime endTime = first.startTime().addMSecs(first.duration().msecsSinceStartOfDay());

            if (endTime > last.startTime())
            {
                std::string msg = "Student Session Conflict for Group {}:\nSessionIDs {}, {} conflict!\nSession A ends {}, Session B starts {}";
                std::string confStr = formatStr(msg, group.name(), first.id(), last.id(),
                Time::getDateTimeString(endTime),Time::getDateTimeString(last.startTime()));
                conflicts.push_back(confStr);
            }
        }
    }

    // Retrieve Staff conflicts
    auto staff = Accounts::getStaff();
    for (auto& staffMember : staff)
    {
        auto sessions = Sessions::getStaffSessions(staffMember.id());
        std::sort(sessions.begin(), sessions.end(), [](auto& _sessA, auto& _sessB){
            return _sessA.startTime() < _sessB.startTime();
        });

        // Check each pair of sessions to ensure the endTime of A does not pass the startTime of B
        for (int i = 0; i < int(sessions.size()) - 1; i++)
        {
            auto& first = sessions[i], last = sessions[i+1];
            QDateTime endTime = first.startTime().addMSecs(first.duration().msecsSinceStartOfDay());

            if (endTime > last.startTime())
            {
                std::string msg = "Staff Session Conflict:\nSessionIDs {}, {} conflict!\nSession A ends {}, Session B starts {}";
                std::string confStr = formatStr(msg, first.id(), last.id(),Time::getDateTimeString(endTime),
                                                Time::getDateTimeString(last.startTime()));
                conflicts.push_back(confStr);
            }
        }
    }

    printf("%s\n", conflicts.empty() ? "No Conflicts Found" : "Conflicts:");
    for (auto& conflict : conflicts)
    {
        printf("\n|\n%s", conflict.c_str());
    }

    return CMD_OK;
}