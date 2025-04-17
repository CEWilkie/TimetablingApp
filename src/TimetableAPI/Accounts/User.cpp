//
// Created by cew05 on 07/04/2025.
//

#include "User.h"

using namespace Timetabling::Accounts;

User::User() = default;
User::User(const ModifiableRecord& _record) : ModifiableRecord(_record) {}
User::~User() = default;

bool User::setOwner(const std::string& _firstName, const std::string& _lastName)
{
    std::string fname = _firstName, lname = _lastName;
    fname.erase(std::remove_if(fname.begin(), fname.end(), isspace), fname.end());
    lname.erase(std::remove_if(lname.begin(), lname.end(), isspace), lname.end());

    if (fname.empty() || lname.empty())
    {
        err = SQLITE_OK;
        errMsg = "Invalid fields given for name";
        return false;
    }

    return Set("accountOwner", formatStr("{} {}", fname, lname));
}

bool User::setPassword(const std::string& _rawPass)
{
    std::string pswd = _rawPass;
    pswd.erase(std::remove_if(pswd.begin(), pswd.end(), isspace), pswd.end());

    if (pswd.length() < 6)
    {
        err = SQLITE_OK;
        errMsg = "Password size must be at minimum 6 (whitespace not permitted)";
        return false;
    }

    return Set("encPassword", encryptStr(id(), _rawPass));
}

User::Type User::userType()
{
    return accountType;
}

int User::id()
{
    return std::stoi(Get("id"));
}

std::string User::accountOwner()
{
    return Get("accountOwner");
}

Student::Student() = default;

Student::Student(const ModifiableRecord& _record) : User(_record)
{
    accountType = student;
}

Student::Student(const Record & _record)
: User(ModifiableRecord(_record, tblStudent, dataBase))
{
    accountType = student;
}

bool Student::setType(char _newType)
{
    // Require type N or T
    if (_newType != 'N' && _newType != 'T') {
        err = SQLITE_OK;
        errMsg = "Invalid student type. Must be N or T";
        return false;
    }

    return Set("type", std::string({_newType}));
}

char Student::type()
{
    std::string typeStr = Get("type");

    return (typeStr.empty() ? 'U' : typeStr[0]);
}

double Student::attendance()
{
    std::string attendanceStr = Get("attendance");
    double attendance = 100;
    try {
        attendance = std::stod(attendanceStr);
    }
    catch (std::exception& e) {}

    return attendance;
}

std::string Student::idStr()
{
    return type() + std::to_string(id());
}

Staff::Staff() = default;

Staff::Staff(const ModifiableRecord &_record) : User(_record)
{
    accountType = (admin() ? Type::admin : Type::staff);
}

Staff::Staff(const SQLiteInterface::Record &_record)
: User(ModifiableRecord(_record, tblStaff, dataBase))
{
    accountType = (admin() ? Type::admin : Type::staff);
}

bool Staff::setUsername(const std::string &_newUser)
{
    // Unique names only
    if (getStaff(_newUser) != nullptr)
    {
        err = SQLITE_FAIL;
        errMsg = "Invalid username. Must be unique";
        return false;
    }

    // Min Length met
    if (_newUser.length() < 5) {
        err = SQLITE_OK;
        errMsg = "Invalid username length, must be at minimum 4";
        return false;
    }

    return Set("username", _newUser);
}

bool Staff::setAdmin(bool _isAdmin)
{
    return Set("isadmin", std::to_string(_isAdmin));
}

std::string Staff::userName()
{
    return Get("username");
}

bool Staff::admin()
{
    int admin = std::stoi(Get("isadmin"));
    return admin; // 0 or 1
}