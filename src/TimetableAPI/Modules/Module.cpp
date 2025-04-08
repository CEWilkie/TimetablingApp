//
// Created by cew05 on 08/04/2025.
//

#include "Module.h"

using namespace Timetabling::Modules;

Module::Module() = default;
Module::Module(const SQLiteInterface::ModifiableRecord &_record) : ModifiableRecord(_record) {}
Module::Module(const SQLiteInterface::Record &_record) : ModifiableRecord(_record, tblModule, dataBase) {}

bool Module::setName(const std::string &_name)
{
    // Enforce min length of 4
    if (_name.length() < 4)
    {
        err = SQLITE_OK;
        errMsg = "Name length must be 4 or greater";
        return false;
    }

    // Name must be unique
    if (getModule(_name) != nullptr)
    {
        err = SQLITE_FAIL;
        errMsg = "Module Name must be unique";
        return false;
    }

    return Set("name", _name);
}

int Module::id()
{
    std::string idStr = Get("id");
    return std::stoi(idStr);
}

std::string Module::name()
{
    return Get("name");
}