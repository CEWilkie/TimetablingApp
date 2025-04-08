//
// Created by cew05 on 05/04/2025.
//

#include "../TimetableAPI.h"

using namespace Timetabling;
using Accounts::StudentPtr, Accounts::StaffPtr, Accounts::Students;

const std::string tblStudent = "Student";
const std::string tblStaff = "Staff";

std::string Accounts::encryptStr(const std::string& _someStr)
{
    std::string toEncrypt = "encryptPrefix" + _someStr;
    std::string key = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::string res;

    for (int c = 0; c < _someStr.length(); c++) {
        if (c >= key.length())
            res += char(_someStr[c] ^ key[c-key.length()]);
        else
            res += char(_someStr[c] ^ key[c]);
    }

    return res;
}

Students Accounts::getStudents(Records _studentRecords)
{
    std::vector<Accounts::Student> students {};
    std::transform(_studentRecords.begin(), _studentRecords.end(), students.begin(), [&](const Record& record){
        auto student = Accounts::Student(ModifiableRecord(tblStudent, dataBase, record));
        return student;
    });

    return students;
}

StudentPtr Accounts::getStudent(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    // Ensure student exists
    int res = c.executeChecked(formatStr("select * from {} where id = {}", tblStudent, _id));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    return Student::makeUnique(c.getRecords()[0]);
}

StaffPtr Accounts::getStaff(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    // Ensure staff exists
    int res = c.executeChecked(formatStr("select * from {} where id = {}", tblStaff, _id));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    return Staff::makeUnique(c.getRecords()[0]);
}

StaffPtr Accounts::getStaff(const std::string &_username)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    // Ensure staff exists
    int res = c.executeChecked(formatStr("select * from {} where username = ?", tblStaff), {_username});
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    return Staff::makeUnique(c.getRecords()[0]);
}

StudentPtr Accounts::studentAttemptLogin(int _id, const std::string& _rawPass)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    // Fetch record of Student where successful
    std::string sql = "select id from {} where id = {} and (encPassword = ? or encPassword is null)";
    int res = c.executeChecked(formatStr(sql, tblStudent, _id), {encryptStr(_rawPass)});
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    // return student account using id
    return getStudent(std::stoi(c.getRecords()[0]["id"]));
}

StaffPtr Accounts::staffAttemptLogin(const std::string& _user, const std::string& _rawPass)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    // Fetch record of Staff where successful
    std::string sql = "select id from Staff where username = ? and (encPassword = ? or encPassword is null)";
    int res = c.executeChecked(formatStr(sql, tblStaff), {_user, encryptStr(_rawPass)});
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    // Create modifiable Record
    return getStaff(std::stoi(c.getRecords()[0]["id"]));
}

StudentPtr Accounts::createStudent(char _type, const std::string& _accountOwner)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Create Student Account
    std::string sql = "insert into {} (type, accountOwner) values ({}, ?)";
    int res = c.executeChecked(formatStr(sql, tblStudent, _type), {_accountOwner});
    if (res != SQLITE_OK) return nullptr;

    // Retrieve id using autoincrement sequence value
    res = c.executeChecked(formatStr("select seq from sqlite_sequence where name = {}", tblStudent));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    // Return student account using id
    return getStudent(std::stoi(c.getRecords()[0]["seq"]));
}

StaffPtr Accounts::createStaff(const std::string &_user, const std::string &_accountOwner)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Create staff account
    std::string sql = "insert into {} (username, accountOwner) values (?, ?)";
    int res = c.executeChecked(formatStr(sql, tblStaff), {_user, _accountOwner});
    if (res != SQLITE_OK) return nullptr;

    // Retrieve id using autoincrement sequence value
    res = c.executeChecked(formatStr("select seq from sqlite_sequence where name = {}", tblStaff));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    // Return staff account using id
    return getStaff(std::stoi(c.getRecords()[0]["seq"]));
}

StudentPtr Accounts::removeStudent(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Get record of Student to make sure it exists
    StudentPtr student = getStudent(_id);
    if (student == nullptr) return nullptr;

    // Remove student
    int res = c.executeChecked(formatStr("delete from {} where id = {}", tblStudent, _id));
    if (res != SQLITE_OK) return nullptr;

    return student;
}

StaffPtr Accounts::removeStaff(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Get record of Staff to make sure it exists
    StaffPtr staff = getStaff(_id);
    if (staff == nullptr) return nullptr;

    // Remove staff
    int res = c.executeChecked(formatStr("delete from {} where id = {}", tblStaff, _id));
    if (res != SQLITE_OK) return nullptr;

    return staff;
}
