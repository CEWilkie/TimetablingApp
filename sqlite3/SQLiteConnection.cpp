//
// Created by cew05 on 16/10/2024.
//

#include "SQLiteInterface.h"

using namespace SQLiteInterface;

/**
 * SQLiteInterface::Connection
 */


Connection::Connection() = default;

Connection::Connection(const std::string &_file, const int _flags) {
    OpenDatabase(_file, _flags); // returned sqlresult ignored
}

Connection::~Connection() {
    // close database when object goes out of scope
    sqlite3_close(db);
    db = nullptr;
}


/*
* Closes any prior open database
* Opens the specified database file with the passed flags
* will ensure database is closed upon error, and returns sqlResult to indicate success of the operation
*/

int Connection::OpenDatabase(const std::string &_file, const int _flags) {
    // ensure any previously opened database is closed
    sqlite3_close(db);

    // set flags
    flags = _flags;

    // Attempt to open provided file with flags
    sqlResult = sqlite3_open_v2(_file.c_str(), &db, flags, nullptr);
    if (sqlResult != SQLITE_OK) {
        errMsg = sqlite3_errmsg(db);
        sqlite3_close(db);
        db = nullptr;
    }

    // Enable Foreign Keys for cascading deletes
    sqlite3_exec(db, "PRAGMA foreign_keys = ON", nullptr, nullptr, nullptr);

    return sqlResult;
}


int Connection::AttachDatabase(const std::string &_file, const std::string &_databaseName) {
    std::string attachFunction = "attach '" + _file + "' as '" + _databaseName + "'";
    return ExecuteUnchecked(attachFunction);
}




/**
 * @brief
* executes upon the database
* clears the last query's record results
* if a database is not opened prior to Execute being called, it will return an error.
* returns errors from unsuitable functions.
*/

int Connection::Execute(const std::string &_function, const std::vector<Types> &_argTypes,
                        const std::vector<std::string> &_argStrings) {
    queryResults.clear();

    sqlite3_stmt *stmt;
    sqlResult = sqlite3_prepare_v2(db, _function.c_str(), _function.length(), &stmt, nullptr);
    if (sqlResult != SQLITE_OK) {
        errMsg = sqlite3_errmsg(db);
        printf("statement preparation error: %s\n", errMsg.c_str());
        return sqlResult;
    }

    for (int a = 0; a < _argStrings.size(); a++) {
        // retrieve argument and type
        Types type = _argTypes[a];
        const std::string &arg = _argStrings[a];

        switch (type) {
            case Types::integer:
                sqlResult = sqlite3_bind_int(stmt, a + 1, std::stoi(arg));
                break;

            case Types::real:
                sqlResult = sqlite3_bind_double(stmt, a + 1, std::stod(arg));
                break;

            default: //RDT::TEXT
                sqlResult = sqlite3_bind_text(stmt, a + 1, arg.c_str(), -1, SQLITE_STATIC);
        }

        if (sqlResult != SQLITE_OK) {
            errMsg = sqlite3_errmsg(db);
            printf("argument binding error on column %d: %s\n", a, errMsg.c_str());
            return sqlResult;
        }

        a++;
    }

    // step as necessary
    while ((sqlResult = sqlite3_step(stmt)) != SQLITE_DONE) {
        printf("row retrieved");
        if (sqlResult == SQLITE_FAIL) {
            printf("search failed");
            errMsg = sqlite3_errmsg(db);
            return sqlResult;
        }

        // Retrieve data returned, create new record to store
        if (sqlResult == SQLITE_ROW) {
            printf("record found");

            Table::fieldNames columnNames;
            Table::values columnData;


            for (int a = 0; a < _argStrings.size(); a++) {
                std::string colName = sqlite3_column_name(stmt, a);
                columnNames.push_back(colName);
                printf("%s", columnNames.back().c_str());

                Types type = _argTypes[a];
                std::string colData;
                switch (type) {
                    case Types::integer:
                        colData = std::to_string(sqlite3_column_int(stmt, a + 1));
                        break;

                    case Types::real:
                        colData = std::to_string(sqlite3_column_double(stmt, a + 1));
                        break;

                    default: //RDT::TEXT
                        colData = std::string((const char *) sqlite3_column_text(stmt, a + 1));
                }
                columnData.push_back(colData);
            }

            queryResults.emplace_back(columnNames, columnData);
        }

    }

    printf("record found");

    Table::fieldNames columnNames;
    Table::values columnValues;

    for (int a = 0; a < _argStrings.size(); a++) {
        std::string colName = sqlite3_column_name(stmt, a);
        columnNames.push_back(colName);
        printf("%s", columnNames.back().c_str());

        Types type = _argTypes[a];
        std::string colData;
        switch (type) {
            case Types::integer:
                colData = std::to_string(sqlite3_column_int(stmt, a + 1));
                break;

            case Types::real:
                colData = std::to_string(sqlite3_column_double(stmt, a + 1));
                break;

            default: //RDT::TEXT
                try {
                    colData = std::string((const char *) sqlite3_column_text(stmt, a + 1));
                } catch (std::exception &e) {

                }
        }
        columnValues.push_back(colData);
    }

    queryResults.emplace_back(columnNames, columnValues);


    sqlResult = sqlite3_finalize(stmt);

//    char* charErrMsg {};
//    sqlResult = sqlite3_exec(db, _function.c_str(), SQLite::FetchResults, this, &charErrMsg);
//    errMsg = (charErrMsg ? charErrMsg : "no error");
    return sqlResult;
}


int Connection::ExecuteUnchecked(const std::string &_function) {
    queryResults.clear();

    char *charErrMsg {};
    sqlResult = sqlite3_exec(db, _function.c_str(), Connection::FetchResults, this, &charErrMsg);
    errMsg = (charErrMsg ? charErrMsg : "no error");
//    delete charErrMsg;
    return sqlResult;
}


/*
* console output of all returned data elements from previous executed instruction
*/

void Connection::OutputResults() const {
    if (queryResults.empty()) return;

    printf("QUERY RESULTS:\n");

    // output column names
    for (int i = 0; i < queryResults[0].GetFields().size(); i++) {
        printf("| %s |", queryResults[0].GetFields()[i].c_str());
    }
    printf("\n");

    for (const auto &record: queryResults) {
        for (int i = 0; i < record.NumFields(); i++) {
            printf("| %s |", record.GetValues()[i].c_str());
        }
        printf("\n");
    }

    printf("END \n");
}


/*
* Retrieves the latest encountered error from execute or open database
* will clear stored error values upon retrieval
*/

std::pair<int, std::string> Connection::GetLatestError() {
    std::pair latest{sqlResult, errMsg};
    sqlResult = SQLITE_OK;
    errMsg = "no error";
    return latest;
}

int Connection::Update(int _numCols, char** _colData, char** _colNames) {
    Table::fieldNames columnNames;
    Table::values columnData;

    for (int i = 0; i < _numCols; i++) {
        std::string data = (_colData[i] == nullptr) ? "" : _colData[i];
        columnData.emplace_back(data);
        columnNames.emplace_back(_colNames[i]);
    }

    queryResults.emplace_back(columnNames, columnData);
    return 0;
}

int Connection::FetchResults(void* _instance, const int _numCols, char** _colData, char** _colNames) {
    if (_instance == nullptr) {
        printf("no valid instance provided");
        return -1;
    }

    return ((Connection*)_instance)->Update(_numCols, _colData, _colNames);
}

