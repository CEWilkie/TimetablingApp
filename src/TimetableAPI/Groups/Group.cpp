//
// Created by cew05 on 08/04/2025.
//

#include "Group.h"

#include <algorithm>

using namespace Timetabling::Groups;

Group::Group() = default;
Group::Group(const SQLiteInterface::ModifiableRecord &_record) : ModifiableRecord(_record) {}
Group::Group(const SQLiteInterface::Record &_record)
: ModifiableRecord(_record, tblGroup, dataBase) {}

bool Group::setName(const std::string &_name)
{
    // Require unique name
    if (getGroup(_name) != nullptr)
    {
        err = SQLITE_FAIL;
        errMsg = "Group Name must be unique";
        return false;
    }

    // Require format X_N where X may be str of any length > 1, and always followed by _ and some number
    if (_name.length() < 3)
    {
        err = SQLITE_OK;
        errMsg = "Group name does not match format [str]_[int]";
        return false;
    }

    size_t sep = _name.find('_');
    if (sep == std::string::npos)
    {
        err = SQLITE_OK;
        errMsg = "Group name does not match format [str]_[int]";
        return false;
    }

    std::string groupName = _name.substr(0, sep);
    std::string num = _name.substr(sep+1, std::string::npos);

    try { std::stoi(num); }
    catch (std::invalid_argument& ia)
    {
        err = SQLITE_OK;
        errMsg = "Group name does not match format [str]_[int]";
        return false;
    }

    return Set("name", _name);
}

int Group::id()
{
    std::string idStr = Get("id");
    return std::stoi(idStr);
}

std::string Group::name()
{
    return Get("name");
}