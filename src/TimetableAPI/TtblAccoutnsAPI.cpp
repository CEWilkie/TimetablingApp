//
// Created by cew05 on 05/04/2025.
//

#include "TimetableAPI.h"

using namespace Timetabling;

const std::string tblStudent = "Student";
const std::string tblStaff = "Staff";

std::string Accounts::encryptStr(const std::string& _someStr)
{
    std::string key = "beansborisseventeensixtythree";
    std::string res;

    for (int c = 0; c < _someStr.length(); c++) {
        if (c >= key.length())
            res += char(_someStr[c] ^ key[c-key.length()]);
        else
            res += char(_someStr[c] ^ key[c]);
    }

    return res;
}

ModifiableRecordPtr Accounts::getStudent(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    // Ensure student exists
    int res = c.executeChecked(formatStr("select * from {} where id = {}", tblStudent, _id));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    // Create modifiable record
    ModifiableRecord record = ModifiableRecord("Student", dataBase, c.getRecords()[0]);

}

ModifiableRecordPtr Accounts::getStaff(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

}

ModifiableRecordPtr Accounts::studentAttemptLogin(int _id, const std::string& _rawPass)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

}

ModifiableRecordPtr Accounts::staffAttemptLogin(const std::string& _user, const std::string& _rawPass)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

}

RecordPtr Accounts::createStudent(int _id, const std::string& _accountOwner)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);
}

RecordPtr Accounts::createStaff(const std::string &_user, const std::string &_accountOwner)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);
}

RecordPtr Accounts::removeStudent(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);
}

RecordPtr Accounts::removeStaff(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);
}
