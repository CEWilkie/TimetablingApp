//
// Created by cew05 on 30/11/2024.
//

#include "SQLiteInterface.h"

SQLiteInterface::SQLiteInterface(const std::string& _tableName, const std::string& _databasePath) {
//    tableName = _tableName;
//    dbPath = _databasePath;
}




bool SQLiteInterface::SQLiteCreate(const SQLiteTable& _table, const fields& _recordFields, const values& _recordValues) {
    SQLite db;
    if (db.OpenDatabase(_table.GetDBPath(), SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB %s: %s\n",
               _table.GetDBPath().c_str(), db.GetLatestError().second.c_str());
        return false;
    }

    std::string sql = "insert into " + _table.GetName() + " ( ";

    for (const auto& field : _recordFields) {
        if (field == _recordFields.back())
            sql += (field + " ) values ('");
        else
            sql += (field + ", ");
    }

    for (const auto& value : _recordValues) {
        if (value == _recordFields.back())
            sql += (value + "' )");
        else
            sql += (value + "', '");
    }

    // TODO: Execute Unchecked is unsafe
    if (db.ExecuteUnchecked(sql) != SQLITE_OK) {
        printf("FAILED TO CREATE %s: %s\n",
               _table.GetName().c_str(), db.GetLatestError().second.c_str());
        return false;
    }

    return true;
}




bool SQLiteInterface::SQLiteDelete(const SQLiteTable& _table, int _recordID) {
    SQLite db;
    if (db.OpenDatabase(_table.GetDBPath(), SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB %s: %s\n",
               _table.GetDBPath().c_str(), db.GetLatestError().second.c_str());
        return false;
    }

    std::string sql = "delete from " + _table.GetName() + " where id = " + std::to_string(_recordID);

    // TODO: Execute Unchecked is unsafe
    if (db.ExecuteUnchecked(sql) != SQLITE_OK) {
        printf("FAILED TO CREATE %s: %s\n",
               _table.GetName().c_str(), db.GetLatestError().second.c_str());
        return false;
    }

    return true;
}




bool SQLiteInterface::SQLiteUpdate(const SQLiteTable& _table, int _recordID, const fields& _updateRecordFields, const values& _newRecordValues) {
    SQLite db;
    if (db.OpenDatabase(_table.GetDBPath(), SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB %s: %s\n",
               _table.GetDBPath().c_str(), db.GetLatestError().second.c_str());
        return false;
    }

    std::string sql = "update " + _table.GetName() + " set ";

    for (int f = 0; f < _updateRecordFields.size(); f++) {
        const std::string& field = _updateRecordFields[f];

        sql += (field + " = '" + _newRecordValues[f] + "'");
        sql += (field == _updateRecordFields.back()) ? " " : ", ";
    }

    sql += "where id = " + std::to_string(_recordID);

    // TODO: Execute Unchecked is unsafe
    if (db.ExecuteUnchecked(sql) != SQLITE_OK) {
        printf("FAILED TO CREATE %s: %s\n",
               _table.GetName().c_str(), db.GetLatestError().second.c_str());
        return false;
    }
}




SQLiteRecord::list SQLiteInterface::SQLiteFetch(const SQLiteTable& _table, const values& _retrieveFields, const values& _searchFields, const values& _searchValues) {
    SQLite db;
    if (db.OpenDatabase(_table.GetDBPath(), SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB %s: %s\n",
               _table.GetDBPath().c_str(), db.GetLatestError().second.c_str());
        return {};
    }

    std::string sql = "select ";

    for (const auto& field : _retrieveFields) {
        sql += (field);
        sql += (field == _retrieveFields.back()) ? " " : ", ";
    }

    sql += "from " + _table.GetName() + " where ";

    for (int f = 0; f < _searchFields.size(); f++) {
        const std::string& field = _searchFields[f];

        if (_table.GetFieldType(field) == SQLiteTable::types::text)
            sql += (field + " like '" + _searchValues[f] + "' || '%'");
        else if (_table.GetFieldType(field) == SQLiteTable::types::numeric)
            sql += (field + " like '" + _searchValues[f] + "' || '%'");
        else if (_table.GetFieldType(field) == SQLiteTable::types::list)
            sql += (field + " like '%' || '" + _searchValues[f] + "' || ',%'");

        sql += (field == _searchFields.back()) ? " " : ", ";
    }

    // TODO: Execute Unchecked is unsafe
    if (db.ExecuteUnchecked(sql) != SQLITE_OK) {
        printf("FAILED TO CREATE %s: %s\n",
               _table.GetName().c_str(), db.GetLatestError().second.c_str());
        return {};
    }

    auto records = db.GetRecords();

    for (const auto& record : records) {

    }

    return {};
}



