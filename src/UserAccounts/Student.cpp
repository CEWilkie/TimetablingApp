//
// Created by cew05 on 10/10/2024.
//

#include "Student.h"

using namespace SQLiteInterface;

Student::Student(char _type, int _id, const std::string &_name) : UserAccount(_id, "", _name) {
    studentType = _type;
    accountType = UserAccountType::student;

    // account name is combo of _type + _id
    std::string idStr = std::to_string(_id);
    idStr.insert(0, idStr.length()-7, '0');
    idStr.insert(0, 1, studentType);
    accountName = idStr;
}



/**
 * @brief
 * Function used to search user database for a particular id.
 * If the passwords match then return a student account from stored user data.
 *
 * @param _id of student
 * @param _password an unencrypted password string to check against stored encrypted password
 */

std::unique_ptr<Student> Student::AttemptLogin(int _id, const std::string &_password) {

    Table::fieldNames fetch {"type", "id", "name"};
    Table::fields search {{"id", Types::exact}, {"password", Types::exact}};
    Table::values use {std::to_string(_id), EncryptString(_password)};

    Records records = STUDENT.Fetch(fetch, search, use);

    // username or password not found / wrong
    if (records.empty())
        return nullptr;

    Table::values studentInfo = records[0].GetValues();
    return std::make_unique<Student>(studentInfo[0][0], std::stoi(studentInfo[1]), studentInfo[2]);
}
