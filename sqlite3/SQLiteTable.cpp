//
// Created by cew05 on 30/11/2024.
//

#include "SQLiteTable.h"

SQLiteTable::SQLiteTable(const std::string& _dbPath, const SQLiteTable::fields &_fields) {
    dbPath = _dbPath;
    dataFields = _fields;

    int index = 0;
    for (const auto& field : dataFields) {
        dataFieldNames.push_back(field.first);
        fieldIndexes[field.first] = index;
        index++;
    }
}