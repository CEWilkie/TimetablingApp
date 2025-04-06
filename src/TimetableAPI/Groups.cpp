//
// Created by cew05 on 05/04/2025.
//

#include <sstream>
#include <iterator>
#include "TimetableAPI.h"

using namespace Timetabling;

RecordPtr Groups::createGroup(const std::string &_groupName)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Create Group
    int res = c.executeChecked("insert into Groups (name) values (?)", {_groupName});
    if (res != SQLITE_OK) return nullptr;

    // Success return new group
    res = c.executeChecked("select * from Groups where name = ?", {_groupName});
    if (res == SQLITE_OK && !c.getRecords().empty())
    {
        Record group = c.getRecords()[0];
        return std::make_unique<Record>(group);
    }

    return nullptr;
}

RecordPtr Groups::removeGroup(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Fetch group to ensure exists
    int res = c.executeChecked(formatStr("select * from Groups where id = {}", _id));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;
    Record group = c.getRecords()[0];

    // Remove group
    res = c.executeChecked(formatStr("delete from Groups where id = {}", _id));
    if (res != SQLITE_OK) return nullptr;

    return std::make_unique<Record>(group);
}

ModifiableRecordPtr Groups::getGroup(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from Groups where id = {}", _id));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    ModifiableRecord record = ModifiableRecord("Groups", dataBase, c.getRecords()[0]);
    return std::make_unique<ModifiableRecord>(record);
}

Records Groups::getGroups()
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked("select * from Groups");
    if (res != SQLITE_OK) return {};

    return c.getRecords();
}

Records Groups::getGroupStudents(int _groupID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from Student where groupID = {}", _groupID));
    if (res != SQLITE_OK) return {};

    return c.getRecords();
}

bool Groups::addStudentsToGroup(std::vector<int> &_studentIDs, int _groupID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Set all student ids as comma-separated list
    std::string sql = "insert into StudentGroup values ";
    for (int i = 0; i < _studentIDs.size() - 1; i++)
    {
        sql += formatStr("({}, {})", _studentIDs[i], _groupID) + ", ";
    }
    sql += formatStr("({}, {})", _studentIDs.back(), _groupID);

    int res = c.executeChecked(sql);
    return res == SQLITE_OK;
}

bool Groups::removeStudentsFromGroup(std::vector<int> &_studentIDs, int _groupID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    std::ostringstream sql("delete from StudentGroup where groupID = {} and studentID in (");
    std::copy(_studentIDs.begin(), _studentIDs.end()-1, std::ostream_iterator<int>(sql, ","));
    sql << _studentIDs.back() << ")";

    int res = c.executeChecked(formatStr(sql.str(), _groupID));
    return res == SQLITE_OK;
}
