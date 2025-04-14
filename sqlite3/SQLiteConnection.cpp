//
// Created by cew05 on 16/10/2024.
//

#include "SQLiteInterface.h"

using namespace SQLiteInterface;

/**
 * SQLiteInterface::Connection
 */

Connection::Connection(const std::string& _file, const int _flags) {
    dbPath = _file;
    flags = _flags;
}

Connection::~Connection() {
    closeConnection();
}

int Connection::openConnection()
{
    // Attempt to open provided file with flags
    sqlResult = sqlite3_open_v2(dbPath.c_str(), &db, flags, nullptr);
    if (sqlResult != SQLITE_OK) {
        errMsg = sqlite3_errmsg(db);
        closeConnection();
        return sqlResult;
    }

    // Enable Foreign Keys for cascading deletes
    sqlResult = sqlite3_exec(db, "PRAGMA foreign_keys = ON", nullptr, nullptr, nullptr);
    return sqlResult;
}

void Connection::closeConnection()
{
    sqlite3_close(db);
    db = nullptr;
}

int Connection::prepareStatement(const std::string &_sql) {
    queryResults.clear();

    sqlResult = sqlite3_prepare_v2(db, _sql.c_str(), (int)_sql.length(), &currentStatement, nullptr);
    if (sqlResult != SQLITE_OK) {
        errMsg = sqlite3_errmsg(db);
        printf("Failed to prepare statement: %s. Cause: %s\n", _sql.c_str(), errMsg.c_str());
    }

    return sqlResult;
}

int Connection::executeStatement() {
    // retrieve results using requested column types
    while ((sqlResult = sqlite3_step(currentStatement)) == SQLITE_ROW)
    {
        ModifiableRecord::Fields columnNames;
        ModifiableRecord::Values columnData;

        const int colCount = sqlite3_column_count(currentStatement);
        for (int c = 0; c < colCount; c++) {
            const char* res = (const char*)sqlite3_column_text(currentStatement, c);
            char esChar = '\0';
            columnData.emplace_back(res == nullptr ? &esChar : res);
            columnNames.emplace_back(sqlite3_column_name(currentStatement, c));
        }

        queryResults.emplace_back(columnNames, columnData);
    }

    if (sqlResult == SQLITE_DONE || sqlResult == SQLITE_OK)
    {
        return sqlite3_finalize(currentStatement);
    }

    errMsg = sqlite3_errmsg(db);
    printf("Failed to execute statement. Cause: %s\n", errMsg.c_str());
    return sqlResult;
}

int Connection::executeChecked(const std::string &_function, const ModifiableRecord::Values&_values) {
    openConnection();
    if (sqlResult != SQLITE_OK) return sqlResult;

    prepareStatement(_function);
    if (sqlResult != SQLITE_OK) return sqlResult;

    for (int c = 1; c < _values.size() + 1; c++)
    {
        sqlResult = sqlite3_bind_text(currentStatement, c, _values[c-1].c_str(), -1, SQLITE_STATIC);
        if (sqlResult != SQLITE_OK) {
            errMsg = sqlite3_errmsg(db);
            printf("Failed to bind value. Cause: %s\n", errMsg.c_str());
            return sqlResult;
        }
    }

//    auto sqlStr = sqlite3_expanded_sql(currentStatement);
//    printf("Final SQL: %s\n", sqlStr);

    sqlResult = executeStatement();

    closeConnection();
    return sqlResult;
}

int Connection::executeUnchecked(const std::string &_function) {
    queryResults.clear();

    openConnection();
    if (sqlResult != SQLITE_OK) return sqlResult;

    char *charErrMsg {};
    sqlResult = sqlite3_exec(db, _function.c_str(), Connection::fetchResults, this, &charErrMsg);
    errMsg = (charErrMsg ? charErrMsg : "no error");
//    delete charErrMsg;

    closeConnection();

    return sqlResult;
}



/*
* console output of all returned data elements from previous executed instruction
*/

void Connection::printRecords() const {
    if (queryResults.empty()) return;

    printf("QUERY RESULTS:\n");

    // output column names
    for (int i = 0; i < queryResults[0].GetFields().size(); i++) {
        printf("| %s |", queryResults[0].GetFields()[i].c_str());
    }
    printf("\n");

    for (const auto &record: queryResults) {
        for (int i = 0; i < record.Size(); i++) {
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

std::pair<int, std::string> Connection::lastError() {
    std::pair latest{sqlResult, errMsg};
    sqlResult = SQLITE_OK;
    errMsg = "no error";
    return latest;
}

int Connection::parseResults(int _numCols, char** _colData, char** _colNames) {
    ModifiableRecord::Fields columnNames;
    ModifiableRecord::Values columnData;

    for (int i = 0; i < _numCols; i++) {
        std::string data = (_colData[i] == nullptr) ? "" : _colData[i];
        columnData.emplace_back(data);
        columnNames.emplace_back(_colNames[i]);
    }

    queryResults.emplace_back(columnNames, columnData);
    return 0;
}

int Connection::fetchResults(void* _instance, const int _numCols, char** _colData, char** _colNames) {
    if (_instance == nullptr) {
        printf("no valid instance provided");
        return -1;
    }

    return ((Connection *) _instance)->parseResults(_numCols, _colData, _colNames);
}

