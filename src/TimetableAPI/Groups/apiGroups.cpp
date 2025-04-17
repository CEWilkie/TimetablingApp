//
// Created by cew05 on 05/04/2025.
//
#include "TimetableAPI.h"

using namespace Timetabling;

Groups::GroupPtr Groups::createGroup(const std::string &_groupName)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Create Group
    int res = c.executeChecked(formatStr("insert into {} (name) values (?)", tblGroup), {_groupName});
    if (res != SQLITE_OK) return nullptr;

    // Success return new Modifiable Record of group
    res = c.executeChecked(formatStr("select * from {} where name = ?", tblGroup), {_groupName});
    if (res != SQLITE_OK || !c.getRecords().empty()) return nullptr;

    // Create unique Group
    return std::make_unique<Group>(c.getRecords()[0]);
}

Groups::GroupPtr Groups::removeGroup(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Fetch group to ensure exists
    GroupPtr group = getGroup(_id);
    if (group == nullptr) return nullptr;

    // Remove group
    int res = c.executeChecked(formatStr("delete from {} where id = {}", tblGroup, _id));
    if (res != SQLITE_OK) return nullptr;

    return group;
}

Groups::GroupPtr Groups::getGroup(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {} where id = {}", tblGroup, _id));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    // Make unique Group
    return std::make_unique<Group>(c.getRecords()[0]);
}

Groups::GroupPtr Groups::getGroup(const std::string &_name)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {} where name = ?", tblGroup), {_name});
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    // Make unique Group
    return std::make_unique<Group>(c.getRecords()[0]);
}

Groups::GroupPtr Groups::getStudentGroup(int _studentID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    std::string sql = "select {}.* from {} join {} where groupID = id and studentID = ?";
    int res = c.executeChecked(formatStr(sql, tblGroup, tblStudentLinkGroup, tblGroup, _studentID));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    // Make unique Group
    return std::make_unique<Group>(c.getRecords()[0]);
}

Groups::Groups Groups::getGroups()
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {}", tblGroup));
    if (res != SQLITE_OK) return {};

    return ModifiableRecord::makeRecords<Group>(c.getRecords());
}

Groups::Groups Groups::getModuleGroups(int _moduleID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    std::string sql = "select {}.* from {} join {} on id = groupID where moduleID = {}";
    int res = c.executeChecked(formatStr(sql, tblGroup, tblGroup, tblModuleLinkGroup, _moduleID));
    if (res != SQLITE_OK) return {};

    return ModifiableRecord::makeRecords<Group>(c.getRecords());
}

Accounts::Students Groups::getGroupStudents(int _groupID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    std::string sql = "select {}.* from {} join {} on id = studentID where groupID = {}";
    int res = c.executeChecked(formatStr(sql, tblStudent, tblStudent, tblStudentLinkGroup, _groupID));
    if (res != SQLITE_OK) return {};

    return ModifiableRecord::makeRecords<Accounts::Student>(c.getRecords());
}

bool Groups::addStudentsToGroup(std::vector<int>& _studentIDs, int _groupID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Set all student ids as comma-separated list
    std::string sql = "insert into {} values ";
    for (int i = 0; i < _studentIDs.size(); i++)
    {
        sql += formatStr("({}, {})", _studentIDs[i], _groupID);
        if (i < _studentIDs.size() - 1) sql += ",";
    }

    int res = c.executeChecked(formatStr(sql, tblStudentLinkGroup));
    return res == SQLITE_OK;
}

bool Groups::removeStudentsFromGroup(std::vector<int>& _studentIDs, int _groupID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    std::ostringstream sql("delete from {} where groupID = {} and studentID in (");
    std::copy(_studentIDs.begin(), _studentIDs.end()-1, std::ostream_iterator<int>(sql, ","));
    sql << _studentIDs.back() << ")";

    int res = c.executeChecked(formatStr(sql.str(), tblStudentLinkGroup, _groupID));
    return res == SQLITE_OK;
}
