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
#include "../../sqlite3/sqlite3.h"

// TODO: improve this
inline std::string EncryptString(const std::string& _s) {
    return _s;
}

// https://www.tutorialspoint.com/sqlite/sqlite_c_cpp.htm

struct QueryResults {
    private:
        int nColumns {};
        std::vector<std::string> columnData {};
        std::vector<std::string> columnNames {};

        int Update(int _argc, char** _argv, char** _azColName) {
            nColumns = _argc;
            for(int i = 0; i<nColumns; i++){
                columnData.emplace_back(_argv[i]);
                columnNames.emplace_back(_azColName[i]);
            }
            return 0;
        }

    public:
        static int UpdateInstance(void* _instance, int _argc, char** _argv, char** _azColName) {
            if (_instance == nullptr) {
                printf("no valid instance provided");
                return -1;
            }
            return ((QueryResults*)_instance)->Update(_argc, _argv, _azColName);
        }

        void OutputResults() const {
            for(int i = 0; i<nColumns; i++){
                printf("%s = %s\n", columnNames[i].c_str(), columnData[i].c_str());
            }
            printf("\n");
        }

        [[nodiscard]] std::string GetColumnValue(int _column) const {
            if (_column < 0 || _column >= nColumns) return "";
            return columnData[_column];
        }
};

// Static Definitions of QueryResults members


/*
 * Function used to search user database for a particular userID.
 * if the passwords match then return create a user account from stored user data and return it.
 * probably should encrypt stored passwords better but shhhh
 */

inline UserAccount* AttemptLogin(const std::string& _userType, const int _userID, const std::string& _password) {
    sqlite3* db;
    QueryResults r {};
    char* errMsg;
    int sqlResult;

    // If the user database does not exist, then fail to log in
    sqlResult = sqlite3_open_v2("../users.db", &db, SQLITE_OPEN_READONLY, nullptr);
    if (sqlResult != SQLITE_OK) {
        printf("%s.\nAssume database does not exist", sqlite3_errmsg(db));
        sqlite3_close(db);
        return nullptr;
    }

    // user database exists, branch into admin/student type login
    UserAccount* account {};

    // STUDENT
    if (_userType == "n" || _userType == "N") {
        std::string search = "select id, password from Student where id = " + std::to_string(_userID) + ";";

        sqlResult = sqlite3_exec(db, search.c_str(), QueryResults::UpdateInstance, &r, &errMsg);
        if (sqlResult != SQLITE_OK) {
            printf("%s\n", errMsg);
        }

        r.OutputResults();

        if (r.GetColumnValue(1) == _password) {
            account = new Student();
        }
    }

    // Close the database and return account/nullptr
    sqlite3_close(db);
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
