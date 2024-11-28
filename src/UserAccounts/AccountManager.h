//
// Created by cew05 on 15/10/2024.
//

#ifndef TIMETABLINGAPP_ACCOUNTMANAGER_H
#define TIMETABLINGAPP_ACCOUNTMANAGER_H

#include <iostream>
#include <fstream>

#include "../../sqlite3/SQLiteActor.h"

#include "Student.h"
#include "Administrator.h"
#include "Staff.h"

// TODO: improve password string encryption for storage in db
inline std::string EncryptString(const std::string& _s) {
    std::string key = "beansborisseventeensixtythree";
    std::string res;

    for (int c = 0; c < _s.length(); c++) {
        if (c >= key.length())
            res += char(_s[c] ^ key[c-key.length()]);
        else
            res += char(_s[c] ^ key[c]);
    }

    return res;
}

// Static Definitions of QueryResults members


/**
 * @brief
 * Function used to search user database for a particular username / ID.
 * if the passwords match then return create a user account from stored user data and return it.
 *
 * @param _userType type of user: N/T for student, A for Admin/Staff
 * @param _username id or username, for student and staff respectively
 * @param _password an unencrypted password string to check against stored encrypted password
 */

inline UserAccount* AttemptLogin(const char _userType, const std::string &_username, const std::string& _password) {
    SQLite login;

    // If the user database does not exist, then fail to log in
    if (login.OpenDatabase("../databases/users.db", SQLITE_OPEN_READONLY) != SQLITE_OK) {
        printf("%s.\nAssume database does not exist", login.GetLatestError().second.c_str());
        return nullptr;
    }

    // user database exists, branch into admin/student type login
    UserAccount* account {};

    // STUDENT (aka not admin)
    if (tolower(_userType) == 'n' || tolower(_userType) == 't') {
        // ensure student id is a number for safe execution
        std::string search;
        try {
            int userid = std::stoi(_username);
            search = "select type, id, name, password from Student where id = " + std::to_string(userid) + ";";
        } catch (std::exception& e) {
            return account;
        }

        if (login.ExecuteUnchecked(search) != SQLITE_OK) {
            printf("select error: %s\n", login.GetLatestError().second.c_str());
            return account;
        }

//        login.OutputResults();

        auto retrieved = login.GetRecordValuesFor({"type", "id", "name", "password"});
        if (!retrieved.empty()) {
            if (retrieved[0][3] == EncryptString(_password)) {
                account = new Student(retrieved[0][0][0], std::stoi(retrieved[0][1]), retrieved[0][2]);
            }
        }
    }

    // ADMIN
    else if (tolower(_userType) == 'a') {
        std::string search = "select username, password, isadmin from Staff where username = '" + _username + "';";
        if (login.ExecuteUnchecked(search) != SQLITE_OK) {
            printf("select error: %s\n", login.GetLatestError().second.c_str());
            return account;
        }

//        login.OutputResults();

        auto retrieved = login.GetRecordValuesFor({"username", "password", "isadmin"});
        if (!retrieved.empty()) {
            printf("%s %s %s\n", retrieved[0][0].c_str(), retrieved[0][1].c_str(), retrieved[0][2].c_str());

            // ADMIN
            if (retrieved[0][1] == EncryptString(_password) && retrieved[0][2] == "1") {
                account = new Administrator(retrieved[0][0]);
            }

            // STAFF
            else if (retrieved[0][1] == EncryptString(_password)) {

            }
        }
    }

    return account;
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

inline bool CreateAccount(char _type, const std::string& _name, const std::string& _password = "password1") {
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
    }

    return true;
}

/**
 * @brief
 * Student Account Updating
 *
 * @returns true if the operation was successful
 *
 * @param _id id of student account to be updated
 * @param _newType new type for student account to be set to
 * @param _newName new name for student account to be set to
 */

inline bool UpdateAccount(int _id, char _newType, const std::string& _newName) {
    SQLite users;
    if (users.OpenDatabase(db::users, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB USERS: %s\n", users.GetLatestError().second.c_str());
        return false;
    }

    std::string defaultPassword = EncryptString("password1");
    std::string userType {_newType};

    std::string updateStudent = "update Student set name = '" + _newName + "', type = '" + userType +
            "' where id = " + std::to_string(_id);

    // TODO: EXECUTE UNCHECKED IS USED! UNSAFE!
    if (users.ExecuteUnchecked(updateStudent) != SQLITE_OK) {
        printf("FAILED TO UPDATE STUDENT: %s\n", users.GetLatestError().second.c_str());
        return false;
    }

    return true;
}

/**
 * @brief
 * Staff/Admin Account Creation
 *
 * @returns true if the operation was successful
 *
 * @param _userName is the account userName
 * @param _owner is the full name of the account owner
 * @param _admin toggle for if the account has admin permissions
 * @param _password is an unencrypted string password for an account. Defaults to "password1"
 */

inline bool CreateAccount(const std::string& _userName, const std::string& _owner, bool _admin, const std::string& _password = "password1") {
    SQLite users;
    if (users.OpenDatabase(db::users, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB USERS: %s\n", users.GetLatestError().second.c_str());
        return false;
    }

    std::string encryptedPassword = EncryptString(_password);

    std::string createStaff = "insert into Staff (username, accountOwner, isadmin, password) values ("
                                "'" + _userName + "', '" + _owner + "', '" + std::to_string(_admin) +
                                "','" + encryptedPassword + "')";

    // TODO: EXECUTE UNCHECKED IS USED! UNSAFE!
    if (users.ExecuteUnchecked(createStaff) != SQLITE_OK) {
        printf("FAILED TO CREATE STUDENT: %s\n", users.GetLatestError().second.c_str());
    }

    return true;
}


/**
 *
 */



#endif //TIMETABLINGAPP_ACCOUNTMANAGER_H
