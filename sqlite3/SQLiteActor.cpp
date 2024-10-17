//
// Created by cew05 on 16/10/2024.
//

#include "SQLiteActor.h"

SQLite::SQLite() = default;
SQLite::SQLite(const std::string &_file, const int _flags) {
    OpenDatabase(_file, _flags); // returned sqlresult ignored
}

SQLite::~SQLite() {
    // close database when object goes out of scope
    sqlite3_close(db);
    db = nullptr;
}



/*
 * Closes any prior open database
 * Opens the specified database file with the passed flags
 * will ensure database is closed upon error, and returns sqlResult to indicate success of the operation
 */

int SQLite::OpenDatabase(const std::string &_file, const int _flags) {
    // ensure any previously opened database is closed
    sqlite3_close(db);

    // Attempt to open provided file with flags
    sqlResult = sqlite3_open_v2(_file.c_str(), &db, _flags, nullptr);
    if (sqlResult != SQLITE_OK) {
        errMsg = sqlite3_errmsg(db);
        sqlite3_close(db);
        db = nullptr;
    }

    return sqlResult;
}



/*
 * executes upon the database
 * clears the last query's record results
 * if a database is not opened prior to Execute being called, it will return an error.
 * returns errors from unsuitable functions.
 */

int SQLite::Execute(const std::string &_function) {
    queryResults.clear();

    char* charErrMsg {};
    sqlResult = sqlite3_exec(db, _function.c_str(), SQLite::FetchResults, this, &charErrMsg);
    errMsg = (charErrMsg ? charErrMsg : "no error");
    delete charErrMsg;
    return sqlResult;
}



/*
 * console output of all returned data elements from previous executed instruction
 */

void SQLite::OutputResults() const {
    if (queryResults.empty()) return;

    printf("QUERY RESULTS:\n");

    // output column names
    for(int i = 0; i<queryResults[0].nColumns; i++){
        printf("| %s |", queryResults[0].columnNames[i].c_str());
    }
    printf("\n");

    for (const auto& record : queryResults) {
        for(int i = 0; i<record.nColumns; i++){
            printf("| %s |", record.columnData[i].c_str());
        }
        printf("\n");
    }

    printf("END \n");
}



/*
 * Retrieves the latest encountered error from execute or open database
 * will clear stored error values upon retrieval
 */

std::pair<int, std::string> SQLite::GetLatestError() {
    std::pair latest{sqlResult, errMsg};
    sqlResult = SQLITE_OK;
    errMsg = "no error";
    return latest;
}



/*
 * Retrieve all data value for column by column name, start index, count
 */

std::vector<std::vector<std::string>> SQLite::GetRecordValuesFor(const std::vector<std::string>& _columns, int _start, int _count) const {
    if (queryResults.empty()) return {};
    std::vector<std::vector<std::string>> fetchedData {};

    // Find the column index
    std::vector<int> columnIndexes {};

    for (const auto& column : _columns) {
        // assume index wasnt found -> column names dont match. put in placeholder column
        columnIndexes.push_back(-1);

        for (int i = 0; i < queryResults[0].nColumns; i++) {
            if (column == queryResults[0].columnNames[i]) {
                columnIndexes.back() = i;
                break;
            }
        }
    }

    // retrieve data
    for (const auto& record : queryResults) {
        std::vector<std::string> recordData {};
        for (const auto& column : columnIndexes) {
            if (column == -1) {
                recordData.emplace_back("NOT FOUND");
            } else {
                recordData.push_back(record.columnData[column]);
            }
        }

        fetchedData.push_back(recordData);
    }

    return fetchedData;
}



int SQLite::Update(int _argc, char **_argv, char **_azColName) {
    Record r;
    r.nColumns = _argc;
    for(int i = 0; i<r.nColumns; i++){
        r.columnData.emplace_back(_argv[i]);
        r.columnNames.emplace_back(_azColName[i]);
    }

    queryResults.push_back(r);
    return 0;
}

int SQLite::FetchResults(void *_instance, const int _numCols, char **_colData, char **_colNames) {
    if (_instance == nullptr) {
        printf("no valid instance provided");
        return -1;
    }

    return ((SQLite*)_instance)->Update(_numCols, _colData, _colNames);
}