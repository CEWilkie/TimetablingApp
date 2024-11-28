//
// Created by cew05 on 10/10/2024.
//

#include "Student.h"

Student::Student(const std::string& _id, const std::string &_name) : UserAccount(_id, _name) {
    fullName = _name;
    studentType = _id[0];
    studentID = std::stoi(_id.substr(1, std::string::npos));
}

