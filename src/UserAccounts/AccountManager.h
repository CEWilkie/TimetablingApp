//
// Created by cew05 on 15/10/2024.
//

#ifndef TIMETABLINGAPP_ACCOUNTMANAGER_H
#define TIMETABLINGAPP_ACCOUNTMANAGER_H

#include <filesystem>
#include <iostream>
#include <fstream>

#include "Student.h"
#include "Administrator.h"
#include "../../sqlite3/SQLiteActor.h"

// TODO: improve this
inline std::string EncryptString(const std::string& _s) {
    return _s;
}

// Static Definitions of QueryResults members


/*
 * Function used to search user database for a particular userID.
 * if the passwords match then return create a user account from stored user data and return it.
 * probably should encrypt stored passwords better but shhhh
 */

inline UserAccount* AttemptLogin(const std::string& _userType, const int _userID, const std::string& _password) {
    SQLite login;

    // If the user database does not exist, then fail to log in
    if (login.OpenDatabase("../users.db", SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("%s.\nAssume database does not exist", login.GetLatestError().second.c_str());
        return nullptr;
    }

    // user database exists, branch into admin/student type login
    UserAccount* account {};

    // STUDENT
    if (_userType == "n" || _userType == "N") {
        std::string search = "select id, name, password from Student where id = " + std::to_string(_userID) + ";";
        if (login.Execute(search) != SQLITE_OK) {
            printf("select error: %s\n", login.GetLatestError().second.c_str());
        }

        login.OutputResults();

        auto retrieved = login.GetRecordValuesFor({"id", "name", "password"}, 0, 1);
        if (!retrieved.empty()) {
            printf("%s %s %s\n", retrieved[0][0].c_str(), retrieved[0][1].c_str(), retrieved[0][2].c_str());
            if (retrieved[0][2] == _password) {
                account = new Student(std::stoi(retrieved[0][0]), retrieved[0][1]);
            }
        }
    }

    return account;
}

// Setup functions for the user database

// CREATE STUDENT TABLE:
//"create table Student("
//"id int primary key not null,"
//"name text,"
//"password text);"

//

#endif //TIMETABLINGAPP_ACCOUNTMANAGER_H
