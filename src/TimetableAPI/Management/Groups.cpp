//
// Created by cew05 on 05/04/2025.
//

#include <sstream>
#include <iterator>
#include <algorithm>
#include "../TimetableAPI.h"

using namespace Timetabling;

const std::string tblGroup = "StudentGroup";
const std::string tblStudent = "Student";
const std::string StudentToGroup = "StudentGroupPair";

ModifiableRecordPtr Groups::createGroup(const std::string &_groupName)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Create Group
    int res = c.executeChecked(formatStr("insert into {} (name) values (?)", tblGroup), {_groupName});
    if (res != SQLITE_OK) return nullptr;

    // Success return new Modifiable Record of group
    res = c.executeChecked(formatStr("select * from {} where name = ?", tblGroup), {_groupName});
    if (res == SQLITE_OK && !c.getRecords().empty())
    {
        return ModifiableRecord::makeUnique(tblGroup, dataBase, c.getRecords()[0]);
    }

    return nullptr;
}

RecordPtr Groups::removeGroup(int _id)
{
    // Fetch group to ensure exists
    RecordPtr record = getGroup(_id);
    if (record == nullptr) return nullptr;

    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Remove group
    int res = c.executeChecked(formatStr("delete from {} where id = {}", tblGroup, _id));
    if (res != SQLITE_OK) return nullptr;

    return record;
}

RecordPtr Groups::getGroup(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {} where id = {}", tblGroup, _id));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    return std::make_unique<Record>(c.getRecords()[0]);
}

Records Groups::getGroups()
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {}", tblGroup));
    if (res != SQLITE_OK) return {};

    return c.getRecords();
}

ModifiableRecordPtr Groups::getModifiable(const SQLiteInterface::RecordPtr& _record)
{
    return ModifiableRecord::makeUnique(tblGroup, dataBase, *_record);
}

std::vector<Accounts::Student> Groups::getGroupStudents(int _groupID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    std::string sql = "select {}.* from {} join {} on id = studentID where groupID = {}";
    formatStr(sql, tblStudent, tblStudent, StudentToGroup, _groupID);

    int res = c.executeChecked(formatStr(sql, tblStudent, StudentToGroup, _groupID));
    if (res != SQLITE_OK) return {};

    Records records = c.getRecords();
    std::vector<Accounts::Student> students {};
    std::transform(records.begin(), records.end(), students.begin(), [&](const Record& record){
       auto student = Accounts::Student(ModifiableRecord(tblStudent, dataBase, record));
       return student;
    });

    return students;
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

    int res = c.executeChecked(formatStr(sql, StudentToGroup));
    return res == SQLITE_OK;
}

bool Groups::removeStudentsFromGroup(std::vector<int>& _studentIDs, int _groupID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    std::ostringstream sql("delete from {} where groupID = {} and studentID in (");
    std::copy(_studentIDs.begin(), _studentIDs.end()-1, std::ostream_iterator<int>(sql, ","));
    sql << _studentIDs.back() << ")";

    int res = c.executeChecked(formatStr(sql.str(), StudentToGroup, _groupID));
    return res == SQLITE_OK;
}
