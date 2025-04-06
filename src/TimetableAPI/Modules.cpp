//
// Created by cew05 on 05/04/2025.
//

#include "TimetableAPI.h"

using namespace SQLiteInterface;
using namespace Timetabling;

RecordPtr Modules::createModule(const std::string& _moduleName)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Create Module
    int res = c.executeChecked("insert into Modules (name) values (?)", {_moduleName});
    if (res != SQLITE_OK) return nullptr;

    // Success, return record of new module
    res = c.executeChecked("select * from Modules where name = ?", {_moduleName});
    if (res == SQLITE_OK)
    {
        Record moduleRecord = c.getRecords()[0];
        return std::make_unique<Record>(moduleRecord);
    }

    return nullptr;
}

RecordPtr Modules::removeModule(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Fetch module to ensure exists
    int res = c.executeChecked(formatStr("select * from Modules where id = {}", _id));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    RecordPtr module = std::make_unique<Record>(c.getRecords()[0]);

    res = c.executeChecked(formatStr("delete from Modules where id = {}", _id));
    if (res != SQLITE_OK) return nullptr;
    return module;
}

ModifiableRecordPtr Modules::getModule(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from Modules where id = {}", _id));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    ModifiableRecord record = ModifiableRecord("Modules", dataBase, c.getRecords()[0]);
    return std::make_unique<ModifiableRecord>(record);
}

Records Modules::getModules() {
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked("select * from Modules");
    if (res != SQLITE_OK) return {};

    return c.getRecords();
}

Records Modules::getStudentModules(int _studentID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    // Get module ID for student
    int res = c.executeChecked("select groupID from Student where id = " + std::to_string(_studentID));
    if (res != SQLITE_OK) return {};

    auto groupID = std::string(c.getRecords()[0]["groupID"]);

    std::string nested = "select moduleID from ModuleGroups where groupID = {}";
    std::string sql = "select * from Modules where id in ({})";

    res = c.executeChecked(formatStr(sql, formatStr(nested, groupID)));
    if (res != SQLITE_OK) return {};

    return c.getRecords();
}

Records Modules::getGroupModules(int _groupID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    std::string nested = "select moduleID from ModuleGroups where groupID = {}";
    std::string sql = "select * from Modules where id in ({})";

    int res = c.executeChecked(formatStr(sql, formatStr(nested, _groupID)));
    if (res != SQLITE_OK) return {};

    return c.getRecords();
}

bool Modules::addModuleToGroup(const Record &_module, const Record &_group)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    std::string name = _module.Get("name") + "_" + _group.Get("name");
    std::string idGr = _group["id"], idMo = _module["id"];

    const std::string sql = "insert into ModuleGroups (name, groupID, moduleID) values (?, {}, {})";
    int res = c.executeChecked(formatStr(sql, idGr, idMo), {name});
    return res == SQLITE_OK;
}

bool Modules::removeModuleFromGroup(int _moduleID, int _groupID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    std::string sql = "delete from ModuleGroups where groupID = {} and moduleID = {}";
    int res = c.executeChecked(formatStr(sql, _moduleID, _groupID));

    return res == SQLITE_OK;
}
