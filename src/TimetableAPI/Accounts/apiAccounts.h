//
// Created by cew05 on 06/04/2025.
//

#ifndef TIMETABLINGAPP_APIACCOUNTS_H
#define TIMETABLINGAPP_APIACCOUNTS_H

namespace Timetabling::Accounts {
    using namespace SQLiteInterface;

    class Student;
    class Staff;
    class User;

    typedef std::vector<Accounts::Student> Students;
    typedef std::unique_ptr<Student> StudentPtr;
    typedef std::unique_ptr<Staff> StaffPtr;

    std::string encryptStr(const std::string& _someStr);
    std::string encryptStr(int _id, const std::string& _someStr);

    StudentPtr getStudent(int _id);
    Students getStudents();
    StaffPtr getStaff(int _id);
    StaffPtr getStaff(const std::string& _username);
    std::vector<Staff> getStaff();

    Accounts::StudentPtr studentAttemptLogin(char _type, int _id, const std::string &_rawPass);
    StaffPtr staffAttemptLogin(const std::string& _user, const std::string& _rawPass);

    StudentPtr createStudent(char _type, const std::string& _accountOwner);
    StaffPtr createStaff(const std::string& _user, const std::string& _accountOwner);
    StudentPtr removeStudent(int _id);
    StaffPtr removeStaff(int _id);
}


#endif //TIMETABLINGAPP_APIACCOUNTS_H
