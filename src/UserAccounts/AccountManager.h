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


/*
 * Function used to search user database for a particular userID.
 * if the passwords match then return create a user account from stored user data and return it.
 * probably should encrypt stored passwords better but shhhh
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
    if (tolower(_userType) == 'n') {
        // ensure student id is a number for safe execution
        std::string search;
        try {
            int userid = std::stoi(_username);
            search = "select id, name, password from Student where id = " + std::to_string(userid) + ";";
        } catch (std::exception& e) {
            return account;
        }

        if (login.ExecuteUnchecked(search) != SQLITE_OK) {
            printf("select error: %s\n", login.GetLatestError().second.c_str());
            return account;
        }

//        login.OutputResults();

        auto retrieved = login.GetRecordValuesFor({"id", "name", "password"}, 0, 1);
        if (!retrieved.empty()) {
            printf("%s %s %s\n", retrieved[0][0].c_str(), retrieved[0][1].c_str(), retrieved[0][2].c_str());
            if (retrieved[0][2] == EncryptString(_password)) {
                account = new Student(retrieved[0][0], retrieved[0][1]);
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

        auto retrieved = login.GetRecordValuesFor({"username", "password", "isadmin"}, 0, 1);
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

// Setup functions for the user database

// CREATE STUDENT TABLE:
//"create table Student("
//"id int primary key not null,"
//"name text,"
//"password text);"

//

#endif //TIMETABLINGAPP_ACCOUNTMANAGER_H
