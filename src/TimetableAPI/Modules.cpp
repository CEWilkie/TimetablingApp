//
// Created by cew05 on 05/04/2025.
//

#include <sstream>
#include <algorithm>
#include <iterator>
#include "TimetableAPI.h"

using namespace Timetabling;

const std::string tblModule = "Module";
const std::string StudentToGroup = "StudentGroupPair";
const std::string ModuleToGroup = "ModuleGroupPair";

ModifiableRecordPtr Modules::createModule(const std::string& _moduleName)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Create Module
    int res = c.executeChecked(formatStr("insert into {} (name) values (?)", tblModule), {_moduleName});
    if (res != SQLITE_OK) return nullptr;

    // Success, return Modifiable Record of new module
    res = c.executeChecked(formatStr("select * from {} where name = ?", tblModule), {_moduleName});
    if (res == SQLITE_OK && !c.getRecords().empty())
    {
        ModifiableRecord record = ModifiableRecord(tblModule, dataBase, c.getRecords()[0]);
        return std::make_unique<ModifiableRecord>(record);
    }

    return nullptr;
}

RecordPtr Modules::removeModule(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Fetch module to ensure exists
    int res = c.executeChecked(formatStr("select * from {} where id = {}", tblModule, _id));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    RecordPtr module = std::make_unique<Record>(c.getRecords()[0]);

    res = c.executeChecked(formatStr("delete from {} where id = {}", tblModule, _id));
    if (res != SQLITE_OK) return nullptr;
    return module;
}

ModifiableRecordPtr Modules::getModule(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {} where id = {}", tblModule, _id));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    ModifiableRecord record = ModifiableRecord(tblModule, dataBase, c.getRecords()[0]);
    return std::make_unique<ModifiableRecord>(record);
}

Records Modules::getModules() {
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {}", tblModule));
    if (res != SQLITE_OK) return {};

    return c.getRecords();
}

Records Modules::getStudentModules(int _studentID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    // Build double nested fetch (yikes)
    std::string nested("select moduleID from {} where groupID in (select groupID from {} where studentID = {})");
    nested = formatStr(nested, ModuleToGroup, StudentToGroup, _studentID);
    int res = c.executeChecked(formatStr("select * from {} where id in ({})", tblModule, nested));
    if (res != SQLITE_OK) return {};

    return c.getRecords();
}

Records Modules::getGroupModules(int _groupID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    std::string nested = formatStr("select moduleID from {} where groupID = {}", ModuleToGroup, _groupID);
    int res = c.executeChecked(formatStr("select * from {} where id in ({})", tblModule, nested));
    if (res != SQLITE_OK) return {};

    return c.getRecords();
}

bool Modules::addModuleToGroup(const Record &_module, const Record &_group)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    std::string name = _module.Get("name") + "_" + _group.Get("name");
    std::string idGr = _group["id"], idMo = _module["id"];

    const std::string sql = "insert into {} (name, groupID, moduleID) values (?, {}, {})";
    int res = c.executeChecked(formatStr(sql, ModuleToGroup, idGr, idMo), {name});
    return res == SQLITE_OK;
}

bool Modules::removeModuleFromGroup(int _moduleID, int _groupID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    std::string sql = "delete from {} where groupID = {} and moduleID = {}";
    int res = c.executeChecked(formatStr(sql, ModuleToGroup, _moduleID, _groupID));

    return res == SQLITE_OK;
}
