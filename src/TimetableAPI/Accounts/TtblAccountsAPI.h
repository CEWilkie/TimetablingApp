//
// Created by cew05 on 06/04/2025.
//

#ifndef TIMETABLINGAPP_TTBLACCOUNTSAPI_H
#define TIMETABLINGAPP_TTBLACCOUNTSAPI_H

namespace Timetabling::Accounts {
    using namespace SQLiteInterface;

    std::string encryptStr(const std::string& _someStr);

    ModifiableRecordPtr getStudent(int _id);
    ModifiableRecordPtr getStaff(int _id);
    ModifiableRecordPtr getStaff(const std::string& _username);

    ModifiableRecordPtr studentAttemptLogin(int _id, const std::string& _rawPass);
    ModifiableRecordPtr staffAttemptLogin(const std::string& _user, const std::string& _rawPass);

    ModifiableRecordPtr createStudent(char _type, const std::string& _accountOwner);
    ModifiableRecordPtr createStaff(const std::string& _user, const std::string& _accountOwner);
    RecordPtr removeStudent(int _id);
    RecordPtr removeStaff(int _id);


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
            explicit Student(const ModifiableRecord &_record);

            bool setType(char _newType);

            char type();
            double attendance();
    };

    class Staff : public User {
        public:
            explicit Staff(const ModifiableRecord &_record);

            bool setUsername(const std::string& _newUser);
            bool setAdmin(bool _isAdmin);

            std::string userName();
    };
}


#endif //TIMETABLINGAPP_TTBLACCOUNTSAPI_H
