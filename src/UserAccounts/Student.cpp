//
// Created by cew05 on 10/10/2024.
//

#include "Student.h"

Student::Student(char _type, int _id, const std::string &_name) : UserAccount(_id, "", _name) {
    studentType = _type;

    // account name is combo of _type + _id
    std::string idStr = std::to_string(_id);
    idStr.insert(0, idStr.length()-7, '0');
    idStr.insert(0, 1, studentType);
    accountName = idStr;
}

