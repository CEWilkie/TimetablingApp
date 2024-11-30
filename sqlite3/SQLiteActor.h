//
// Created by cew05 on 16/10/2024.
//

#ifndef TIMETABLINGAPP_SQLITEACTOR_H
#define TIMETABLINGAPP_SQLITEACTOR_H

#include <string>
#include <vector>

#include "vendor/sqlite3.h"

struct SQLiteRecord {
    typedef std::vector<SQLiteRecord> list;

    int nColumns {};
    std::vector<std::string> columnData {};
    std::vector<std::string> columnNames {};
};

// Record Data Types

enum class RDT {
        INT, TEXT, DOUBLE,
};

/*
 * Interface to simplify the usage of sqlite's functions/api.
 * Will automatically close the database once this class goes out of scope
 */

class SQLite {
    private:
        sqlite3* db {nullptr};
        int flags = SQLITE_OPEN_READONLY;

        std::string errMsg {"no error"};
        int sqlResult {SQLITE_OK};

        // Operation Results
        std::vector<SQLiteRecord> queryResults {};

        int Update(int _argc, char** _argv, char** _azColName);
        static int FetchResults(void* _instance, int _numCols, char** _colData, char** _colNames);

    public:
        SQLite();
        SQLite(const std::string& _file, int _flags);
        ~SQLite();

        int OpenDatabase(const std::string& _file, int _flags);
        int AttachDatabase(const std::string& _file, const std::string& _databaseName);
        int Execute(const std::string& _function, const std::vector<RDT>& _argTypes,
                    const std::vector<std::string>& _argStrings);

        int ExecuteUnchecked(const std::string& _function);

        void OutputResults() const;
        [[nodiscard]] std::pair<int, std::string> GetLatestError();

        [[nodiscard]] std::vector<SQLiteRecord> GetRecords() const {return queryResults; };
        [[nodiscard]] std::vector<std::vector<std::string>> GetRecordValuesFor(const std::vector<std::string>& _columns) const;
};

namespace db {
    static const std::string users = "../databases/users.db";
    static const std::string timetable = "../databases/Timetabling.db";
}
#endif //TIMETABLINGAPP_SQLITEACTOR_H
