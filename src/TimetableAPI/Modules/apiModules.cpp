//
// Created by cew05 on 05/04/2025.
//

#include "../TimetableAPI.h"

using namespace Timetabling;

Modules::ModulePtr Modules::createModule(const std::string& _moduleName)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Create Module
    int res = c.executeChecked(formatStr("insert into {} (name) values (?)", tblModule), {_moduleName});
    if (res != SQLITE_OK) return nullptr;

    // Success, return Modifiable Record of new module
    res = c.executeChecked(formatStr("select * from {} where name = ?", tblModule), {_moduleName});
    if (res != SQLITE_OK || !c.getRecords().empty()) return nullptr;

    return std::make_unique<Module>(c.getRecords()[0]);
}

Modules::ModulePtr Modules::removeModule(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Fetch module to ensure exists
    RecordPtr record = getModule(_id);
    if (record == nullptr) return nullptr;

    int res = c.executeChecked(formatStr("delete from {} where id = {}", tblModule, _id));
    if (res != SQLITE_OK) return nullptr;

    return std::make_unique<Module>(c.getRecords()[0]);
}

Modules::ModulePtr Modules::getModule(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {} where id = {}", tblModule, _id));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    return std::make_unique<Module>(c.getRecords()[0]);
}

Modules::ModulePtr Modules::getModule(const std::string &_name)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {} where name = ?", tblModule), {_name});
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    return std::make_unique<Module>(c.getRecords()[0]);
}

Modules::Modules Modules::getModules() {
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {}", tblModule));
    if (res != SQLITE_OK) return {};

    return Module::makeRecords<Module>(c.getRecords());
}

Modules::Modules Modules::getStudentModules(int _studentID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    // Build double nested fetch (yikes)
    std::string nested("select moduleID from {} where groupID in (select groupID from {} where studentID = {})");
    nested = formatStr(nested, tblModuleLinkGroup, tblStudentLinkGroup, _studentID);
    int res = c.executeChecked(formatStr("select * from {} where id in ({})", tblModule, nested));
    if (res != SQLITE_OK) return {};

    return Module::makeRecords<Module>(c.getRecords());
}

std::vector<Accounts::Staff> Modules::getModuleStaff(int _module)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    std::string sql = "select {}.* from {} join {} on staffID = id where moduleID = {}";
    int res = c.executeChecked(formatStr(sql, tblStaff, tblStaff, tblModuleLinkStaff, _module));
    if (res != SQLITE_OK) return {};

    return ModifiableRecord::makeRecords<Accounts::Staff>(c.getRecords());
}

bool Modules::addStaffToModule(int _moduleID, int _staffID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    std::string sql = "insert into {} values({}, {})";
    int res = c.executeChecked(formatStr(sql, tblModuleLinkStaff, _staffID, _moduleID));

    return res == SQLITE_OK;
}

bool Modules::removeStaffFromModule(int _moduleID, int _staffID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    std::string sql = "delete from {} where moduleID = {} and staffID = {}";
    int res = c.executeChecked(formatStr(sql, tblModuleLinkStaff, _moduleID, _staffID));

    return res == SQLITE_OK;
}

Modules::Modules Modules::getGroupModules(int _groupID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    std::string nested = formatStr("select moduleID from {} where groupID = {}", tblModuleLinkGroup, _groupID);
    int res = c.executeChecked(formatStr("select * from {} where id in ({})", tblModule, nested));
    if (res != SQLITE_OK) return {};

    return Module::makeRecords<Module>(c.getRecords());
}

bool Modules::addModuleToGroup(int _moduleID, int _groupID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    const std::string sql = "insert into {} (groupID, moduleID) values ({}, {})";
    int res = c.executeChecked(formatStr(sql, tblModuleLinkGroup, _groupID, _moduleID));

    return res == SQLITE_OK;
}

bool Modules::removeModuleFromGroup(int _moduleID, int _groupID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    std::string sql = "delete from {} where groupID = {} and moduleID = {}";
    int res = c.executeChecked(formatStr(sql, tblModuleLinkGroup, _moduleID, _groupID));

    return res == SQLITE_OK;
}
