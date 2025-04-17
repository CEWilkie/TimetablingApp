//
// Created by cew05 on 14/04/2025.
//

#include "Room.h"

using namespace Timetabling::Sessions;

Room::Room() = default;
Room::~Room() = default;

Room::Room(const SQLiteInterface::ModifiableRecord &_record) : ModifiableRecord(_record) {}
Room::Room(const SQLiteInterface::Record &_record) : ModifiableRecord(_record, tblRoom, dataBase) {}

int Room::getIntValue(const std::string &_field)
{
    int val = -1;
    try
    {
        val = std::stoi(Get(_field));
    }
    catch (std::invalid_argument&) {}

    return val;
}

int Room::id()
{
    return getIntValue("id");
}

std::string Room::roomStr()
{
    // Pad room number
    std::string roomStr = Get("room");
    while (roomStr.length() < 3) roomStr = "0" + roomStr;

    return building() + roomStr;
}

int Room::roomNum()
{
    return getIntValue("room");
}

std::string Room::building()
{
    return Get("building");
}

int Room::capacity()
{
    return getIntValue("capacity");
}
