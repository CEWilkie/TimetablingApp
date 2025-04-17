//
// Created by cew05 on 14/04/2025.
//

#include "../ConsoleApplication.h"

using namespace Timetabling;

cmdResult ConsoleApplication::createModule(const Args &_args)
{
    if (hasArgument(_args, "moduleName", 0) != CMD_OK) return CMD_FAIL;
    std::string name = _args.front();

    Modules::ModulePtr module = Modules::createModule(name);
    if (module == nullptr) return CMD_FAIL;

    printf("Module %s, id %d, has been registered!", name.c_str(), module->id());
    return CMD_OK;
}

cmdResult ConsoleApplication::createGroup(const Args &_args)
{
    if (hasArgument(_args, "groupName", 0) != CMD_OK) return CMD_FAIL;
    std::string name = _args.front();

    Modules::ModulePtr module = Modules::createModule(name);
    if (module == nullptr) return CMD_FAIL;

    printf("Module %s, id %d, has been registered!", name.c_str(), module->id());
    return CMD_OK;
}

cmdResult ConsoleApplication::createSessionType(const Args &_args)
{
    if (hasArgument(_args, "sessionTypeName", 0) != CMD_OK) return CMD_FAIL;
    std::string name = _args.front();

    RecordPtr sessionType = Sessions::createSessionType(name);
    if (sessionType == nullptr) return CMD_FAIL;

    printf("Session Type %s, id %s, has been registered!", name.c_str(), sessionType->Get("id").c_str());
    return CMD_OK;
}

cmdResult ConsoleApplication::createRoom(const Args &_args)
{
    if (hasArgument(_args, "buildingName", 0) != CMD_OK) return CMD_FAIL;
    std::string buildingName = _args.front();

    if (hasArgument(_args, "roomNum", 0) != CMD_OK) return CMD_FAIL;
    std::string roomNum = _args[1];
    if (isNumerical(roomNum, "roomNum") != CMD_OK) return CMD_FAIL;

    // Ensure room is unique
    Sessions::RoomPtr uniqueRoom = Sessions::getRoom(buildingName, std::stoi(roomNum));
    if (uniqueRoom != nullptr)
    {
        lastErrMsg = formatStr("Room {} is already registered", uniqueRoom->roomStr());
        return CMD_FAIL;
    }

    if (hasArgument(_args, "capacity", 0) != CMD_OK) return CMD_FAIL;
    std::string capacity = _args[2];
    if (isNumerical(roomNum, "capacity") != CMD_OK) return CMD_FAIL;

    Sessions::RoomPtr room = Sessions::createRoom(buildingName, std::stoi(roomNum), std::stoi(capacity));
    if (room == nullptr) return CMD_FAIL;

    printf("Room %s, id %d, has been registered!", room->roomStr().c_str(), room->id());
    return CMD_OK;
}