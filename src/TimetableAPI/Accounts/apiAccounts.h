//
// Created by cew05 on 06/04/2025.
//

#ifndef TIMETABLINGAPP_APIACCOUNTS_H
#define TIMETABLINGAPP_APIACCOUNTS_H

namespace Timetabling::Accounts {
    using namespace SQLiteInterface;
    class Student; class Staff; class User;

    typedef std::vector<Accounts::Student> Students;
    typedef std::unique_ptr<User> UserPtr;
    typedef std::unique_ptr<Student> StudentPtr;
    typedef std::unique_ptr<Staff> StaffPtr;

    std::string encryptStr(const std::string& _someStr);

    Students getStudents(Records _studentRecords);
    StudentPtr getStudent(int _id);
    StaffPtr getStaff(int _id);
    StaffPtr getStaff(const std::string& _username);

    StudentPtr studentAttemptLogin(int _id, const std::string& _rawPass);
    StaffPtr staffAttemptLogin(const std::string& _user, const std::string& _rawPass);

    StudentPtr createStudent(char _type, const std::string& _accountOwner);
    StaffPtr createStaff(const std::string& _user, const std::string& _accountOwner);
    StudentPtr removeStudent(int _id);
    StaffPtr removeStaff(int _id);


    class User {
        public:
            explicit User(const ModifiableRecord& _record);
            ~User();

            bool setOwner(const std::string& _firstName, const std::string& _lastName);
            bool setPassword(const std::string& _rawPass);

            int id();
            std::string accountOwner(bool _oldValue);
            void deleteAccount();

            std::pair<int, std::string> getError();
            void clearErrors();

        protected:
            ModifiableRecord record;
            ModifiableRecord recordOld;

            std::string lastErrMsg;
            int lastErr;

            void setErr(int _err, const std::string& _errMsg);
            bool setValue(const std::string& _field, const std::string& _value);
    };

    class Student : public User {
        public:
            explicit Student(const ModifiableRecord& _record);
            static StudentPtr makeUnique(const Record& _record);

            bool setType(char _newType);

            char type();
            double attendance();
    };

    class Staff : public User {
        public:
            explicit Staff(const ModifiableRecord &_record);
            static StaffPtr makeUnique(const Record& _record);

            bool setUsername(const std::string& _newUser);
            bool setAdmin(bool _isAdmin);

            std::string userName();
    };
}


#endif //TIMETABLINGAPP_APIACCOUNTS_H
