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

    ModifiableRecordPtr studentAttemptLogin(int _id, const std::string& _rawPass);
    ModifiableRecordPtr staffAttemptLogin(const std::string& _user, const std::string& _rawPass);

    ModifiableRecordPtr createStudent(char _type, const std::string& _accountOwner);
    ModifiableRecordPtr createStaff(const std::string& _user, const std::string& _accountOwner);
    RecordPtr removeStudent(int _id);
    RecordPtr removeStaff(int _id);
}


#endif //TIMETABLINGAPP_TTBLACCOUNTSAPI_H
