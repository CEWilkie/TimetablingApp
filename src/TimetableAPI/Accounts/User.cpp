//
// Created by cew05 on 07/04/2025.
//

#include <algorithm>
#include "../TimetableAPI.h"
#include "apiAccounts.h"


using namespace Timetabling::Accounts;

User::User(const ModifiableRecord& _record)
{
    record = _record;
    recordOld = _record;
}

User::~User()
{
    record.PushUpdate();
}

void User::setErr(int _err, const std::string &_errMsg)
{
    lastErr = _err;
    lastErrMsg = _errMsg;
}

bool User::setValue(const std::string &_field, const std::string &_value)
{
    // Ensure field exists in record
    auto iter = std::find(record.GetFields().begin(), record.GetFields().end(), _field);
    if (iter == record.GetFields().end())
    {
        std::string msg = "No such field {} in record from {}";
        setErr(SQLITE_FAIL, formatStr(msg, _field, record.sourceTable()));
        return false;
    }

    // Update value
    std::string oldValue = record.Set(_field, _value);
    recordOld.Set(_field, _value);
    return true;
}

bool User::setOwner(const std::string& _firstName, const std::string& _lastName)
{
    std::string fname = _firstName, lname = _lastName;
    fname.erase(std::remove_if(fname.begin(), fname.end(), isspace), fname.end());
    lname.erase(std::remove_if(lname.begin(), lname.end(), isspace), lname.end());

    if (fname.empty() || lname.empty())
    {
        setErr(SQLITE_OK, formatStr("Invalid fields given for name"));
        return false;
    }

    return setValue("accountOwner", formatStr("{} {}", fname, lname));
}

bool User::setPassword(const std::string& _rawPass)
{
    std::string pswd = _rawPass;
    pswd.erase(std::remove_if(pswd.begin(), pswd.end(), isspace), pswd.end());

    if (pswd.length() < 5)
    {
        setErr(SQLITE_OK, "Password size must be at minimum 4 (whitespace not permitted)");
        return false;
    }

    return setValue("encPassword", encryptStr(_rawPass));
}

std::pair<int, std::string> User::getError()
{
    return {lastErr, lastErrMsg};
}

void User::clearErrors()
{
    lastErr = SQLITE_OK;
    lastErrMsg = "No Error";
}

int User::id()
{
    return std::stoi(record.Get("id"));
}

std::string User::accountOwner(bool _oldValue = false)
{
    if (_oldValue)
        return recordOld.Get("accountOwner");
    else
        return record.Get("accountOwner");
}

void User::deleteAccount()
{
    record.MarkToDelete();
}


Student::Student(const ModifiableRecord& _record) : User(_record)
{}

StudentPtr Student::makeUnique(const SQLiteInterface::Record &_record)
{
    ModifiableRecord record = ModifiableRecord("Student", dataBase, _record);
    return std::make_unique<Student>(record);
}

bool Student::setType(char _newType)
{
    // Require type N or T
    if (_newType != 'N' && _newType != 'T') {
        setErr(SQLITE_OK, "Invalid student type. Must be N or T");
        return false;
    }

    return setValue("type", std::string({_newType}));
}

char Student::type()
{
    std::string typeStr = record.Get("type");

    return (typeStr.empty() ? 'U' : typeStr[0]);
}

double Student::attendance()
{
    std::string attendanceStr = record.Get("attendance");
    double attendance = 100;
    try {
        attendance = std::stod(attendanceStr);
    }
    catch (std::exception& e) {}

    return attendance;
}




Staff::Staff(const ModifiableRecord &_record) : User(_record)
{}

StaffPtr Staff::makeUnique(const SQLiteInterface::Record &_record)
{
    ModifiableRecord record = ModifiableRecord("Staff", dataBase, _record);
    return std::make_unique<Staff>(record);
}

bool Staff::setUsername(const std::string &_newUser)
{
    // Unique names only
    if (getStaff(_newUser) != nullptr)
    {
        setErr(SQLITE_FAIL, "Invalid username. Must be unique");
        return false;
    }

    // Min Length met
    if (_newUser.length() < 5) {
        setErr(SQLITE_OK, "Invalid username length, must be at minimum 4");
        return false;
    }

    return setValue("username", _newUser);
}

bool Staff::setAdmin(bool _isAdmin)
{
    return setValue("isadmin", std::to_string(_isAdmin));
}

std::string Staff::userName()
{
    return record.Get("username");
}