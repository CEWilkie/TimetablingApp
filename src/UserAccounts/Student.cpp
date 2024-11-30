//
// Created by cew05 on 10/10/2024.
//

#include "Student.h"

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

    SQLite login;
    if (login.OpenDatabase(db::users, SQLITE_OPEN_READONLY) != SQLITE_OK) {
        printf("FAILED TO OPEN DB USERS: %s\n", login.GetLatestError().second.c_str());
        return nullptr;
    }

    std::string search = "select type, id, name, password from Student where id = " + std::to_string(_id) + ";";

    if (login.ExecuteUnchecked(search) != SQLITE_OK) {
        printf("FAILED TO EXECUTE STUDENT SEARCH: %s\n", login.GetLatestError().second.c_str());
        return nullptr;
    }

    auto colData = login.GetRecordValuesFor({"type", "id", "name", "password"});
    if (colData.empty()) return nullptr;                                   // id not found
    if (colData[0][3] != EncryptString(_password)) return nullptr;      // password didn't match

    // Success, return the user account
    return std::make_unique<Student>(colData[0][0][0], std::stoi(colData[0][1]), colData[0][2]);
}

/**
 * @brief
 * Student Account Creation
 *
 * @returns true if the operation was successful
 *
 * @param _type is the student type (N/T)
 * @param _name is the full name of the Student
 * @param _password is an unencrypted string password for an account. Defaults to "password1"
 */

bool Student::CreateAccount(char _type, const std::string& _name, const std::string& _password = "password1") {
    SQLite users;
    if (users.OpenDatabase(db::users, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB USERS: %s\n", users.GetLatestError().second.c_str());
        return false;
    }

    std::string typeStr {_type};
    std::string encryptedPassword = EncryptString(_password);

    std::string createStudent = "insert into Student (type, name, password) values ("
                                "'" + typeStr + "', '" + _name + "','" + encryptedPassword + "')";

    // TODO: EXECUTE UNCHECKED IS USED! UNSAFE!
    if (users.ExecuteUnchecked(createStudent) != SQLITE_OK) {
        printf("FAILED TO CREATE STUDENT: %s\n", users.GetLatestError().second.c_str());
        return false;
    }

    return true;
}

/**
 * @brief
 * Deletes the Student Account using _id
 *
 * @param _id id of student account to delete
 */

bool Student::DeleteAccount(int _id) {
    SQLite users;
    if (users.OpenDatabase(db::users, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB USERS: %s\n", users.GetLatestError().second.c_str());
        return false;
    }

    std::string deleteStudent = "delete from Student where id = " + std::to_string(_id);

    // TODO: EXECUTE UNCHECKED IS USED! UNSAFE!
    if (users.ExecuteUnchecked(deleteStudent) != SQLITE_OK) {
        printf("FAILED TO DELETE STUDENT: %s\n", users.GetLatestError().second.c_str());
        return false;
    }

    return true;
}

bool Student::UpdateAccount(int _id, char _newType, const std::string &_newName, int _newGroupID) {
    SQLite users;
    if (users.OpenDatabase(db::users, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB USERS: %s\n", users.GetLatestError().second.c_str());
        return false;
    }

    std::string userType {_newType};

    std::string updateStudent = "update Student set name = '" + _newName + "', type = '" + userType +
                                "', groupID = " + std::to_string(_newGroupID) +
                                " where id = " + std::to_string(_id);

    // TODO: EXECUTE UNCHECKED IS USED! UNSAFE!
    if (users.ExecuteUnchecked(updateStudent) != SQLITE_OK) {
        printf("FAILED TO UPDATE STUDENT: %s\n", users.GetLatestError().second.c_str());
        return false;
    }

    return true;
}

Student::list Student::FetchAccounts(const std::string &_id, const std::string &_type, int _group, int _maxReturn) {
    SQLite users;
    if (users.OpenDatabase(db::users, SQLITE_OPEN_READONLY) != SQLITE_OK) {
        printf("FAILED TO OPEN DB::USERS: %s\n", users.GetLatestError().second.c_str());
        return {};
    }

    if (users.AttachDatabase(db::timetable, "ttbl") != SQLITE_OK) {
        printf("FAILED TO ATTACH DB::TIMETABLE: %s\n", users.GetLatestError().second.c_str());
        return {};
    }

    std::string query = "select Student.type, Student.id, Student.name, Student.groupID from Student"
                        " where Student.type = '" + _type + "'";

    if (!_id.empty()){
        query += " and Student.id like '" + _id + "' || '%'";
    }

    // TODO: Search Students by Group
    // TODO: Execute Unchecked is unsafe

    if (users.ExecuteUnchecked(query) != SQLITE_OK) {
        printf("FAILED TO RETRIEVE STUDENT DATA: %s\n", users.GetLatestError().second.c_str());
        return {};
    }

    // Give warning about high limit value -> could cause issues with data stores if putting into StatusList
    if (_maxReturn > 100) printf("Warning: High Student Account Return Limit");

    // ensure minimum of 1 maxReturn
    _maxReturn = std::max(_maxReturn, 1);

    Student::list list;
    for ( const auto& record : users.GetRecords()) {
        list.emplace_back(record.columnData[0][0], std::stoi(record.columnData[1]),
                          record.columnData[2]);

        if (!record.columnData[3].empty()) {
            Group::list group = Group::FetchGroups("", std::stoi(record.columnData[3]));
            list.back().SetGroup(group[0]);
        }

        _maxReturn--;
        if (_maxReturn <= 0) break;
    }

    return list;
}

