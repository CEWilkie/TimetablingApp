//
// Created by cew05 on 30/11/2024.
//

#ifndef TIMETABLINGAPP_SQLITEINTERFACE_H
#define TIMETABLINGAPP_SQLITEINTERFACE_H

#include "SQLiteActor.h"
#include "SQLiteTable.h"

class SQLiteInterface {
    private:
        static int SQLiteMaxFetch;
        typedef std::vector<std::string> fields;
        typedef std::vector<std::string> values;

    public:
        SQLiteInterface(const std::string& _tableName, const std::string& _databasePath);

        // Static Functions for sqlite db interactions
        static bool SQLiteCreate(const SQLiteTable& _table, const fields& _recordFields, const values& _recordValues);
        static bool SQLiteDelete(const SQLiteTable& _table, int _recordID);
        static bool SQLiteUpdate(const SQLiteTable& _table, int _recordID, const fields& _updateRecordFields, const values& _newRecordValues);
        static SQLiteRecord::list SQLiteFetch(const SQLiteTable& _table, const values& _retrieveFields, const values& _searchFields, const values& _searchValues);

        // Max Fetch Records
        static void SetSQLiteMaxFetch(int _maxFetch) {
            SQLiteMaxFetch = _maxFetch;
            SQLiteMaxFetch = std::max(SQLiteMaxFetch, 1);

            if (SQLiteMaxFetch > 100)
                printf("WARNING: SQLiteMaxFetch is > 100 ( = %d)\n"
                       "Reduce for faster data parsing!\n", SQLiteMaxFetch);
        }
};


#endif //TIMETABLINGAPP_SQLITEINTERFACE_H
