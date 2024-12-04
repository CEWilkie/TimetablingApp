//
// Created by cew05 on 30/11/2024.
//

#include <algorithm>

#include "SQLiteInterface.h"

using namespace SQLiteInterface;

Table::Table(const std::string& _dbPath, const std::string& _tableName) {
    dbPath = _dbPath;
    tableName = _tableName;

    // Retrieve table fields from db
    Connection db(dbPath, SQLITE_OPEN_READONLY);
    db.ExecuteUnchecked("pragma table_info('" + _tableName + "')");

    int index = 0;
    for (const auto& record : db.GetRecords()) {
        field field;
        field.first = record["name"];
        std::string type = record["type"];

        if (type == "INTEGER" || type == "INT")
            field.second = Types::numeric;
        else if (type == "TEXT" && field.first.back() == 's')
            field.second = Types::list;
        else
            field.second = Types::text;

        dataFields.push_back(field);
        dataFieldNames.push_back(field.first);
        fieldIndexes[field.first] = index;
        index++;
    }
}

int Table::GetIndexOfField(const fieldName& _field) const {
    if (fieldIndexes.count(_field) == 0) return -1;
    return fieldIndexes.at(_field);
}



void Table::SetMaxReturn(int _maxReturn) {
    maxReturn = _maxReturn;
    maxReturn = std::max(maxReturn, 1);

    if (maxReturn > 100)
        printf("WARNING: MAXRETURN IS LARGE: %d\nCONSIDER REDUCING IF FETCH TIMES ARE SLOW", maxReturn);
}


void Table::JoinTable(const SQLiteInterface::Table &_table, bool _joinTable) {
    if (_table.tableName == tableName) return;

    if (_joinTable) {
        // Ensure only 1 instance of each table name
        if (std::any_of(joinedTables.begin(), joinedTables.end(), [&](const std::string& tblName){
            return tblName == _table.tableName;
        })) return;

        joinedTables.push_back(_table.tableName);
    }

    else {
        // Remove tableName from joined list
        auto iter = std::find(joinedTables.begin(), joinedTables.end(), _table.tableName);
        joinedTables.erase(iter);
    }

}




bool Table::Create(const fieldNames& _recordFields, const values& _recordValues) const {

    // Open Connection
    Connection db = Connection(dbPath, SQLITE_OPEN_READWRITE);

    std::string sql = "insert into " + tableName + " ( ";
    for (const fieldName& field : _recordFields) {
        if (field == _recordFields.back())
            sql += (field);
        else
            sql += (field + ", ");
    }

    sql += " ) values ( ";

    int fieldIndex = 0;
    for (const value& value : _recordValues) {
        if (fieldIndex == _recordFields.size() - 1) {
            sql += ("'" + value + "' )");
        }
        else {
            sql += ("'" + value + "', ");
        }

        fieldIndex++;
    }

    // Execute Query
    // TODO: ExecuteUnchecked is unsafe!
    if (db.ExecuteUnchecked(sql) != SQLITE_OK) {
        printf("ERROR CREATING NEW %s: %s\n", tableName.c_str(), db.GetLatestError().second.c_str());
        printf("SQL: %s\n", sql.c_str());
        return false;
    }

    // Success, connection closes
    return true;
}

bool Table::Delete(int _recordID) const {

    // Open Connection
    Connection db = Connection(dbPath, SQLITE_OPEN_READWRITE);

    std::string sql = "delete from " + tableName + " where id = " + std::to_string(_recordID);

    // Execute Query
    // TODO: ExecuteUnchecked is unsafe!
    if (db.ExecuteUnchecked(sql) != SQLITE_OK) {
        printf("ERROR DELETING %s RECORDS: %s\n", tableName.c_str(), db.GetLatestError().second.c_str());
        printf("SQL: %s\n", sql.c_str());
        return false;
    }

    // Success, connection closes
    return true;

}

bool Table::Update(int _recordID, const fieldNames& _updateFields, const values& _newValues) const {

    // Open Connection
    Connection db = Connection(dbPath, SQLITE_OPEN_READWRITE);

    std::string sql = "update " + tableName + " set ";

    for (int f = 0; f < _updateFields.size(); f++) {
        const fieldName& field = _updateFields[f];
        const value& value = _newValues[f];

        sql += (field + " = '" + value + "'");
        if (field != _updateFields.back()) sql += ", ";
    }

    sql += " where id = " + std::to_string(_recordID);

    // Execute Query
    // TODO: ExecuteUnchecked is unsafe!
    if (db.ExecuteUnchecked(sql) != SQLITE_OK) {
        printf("ERROR UPDATING %s RECORDS: %s\n", tableName.c_str(), db.GetLatestError().second.c_str());
        printf("SQL: %s\n", sql.c_str());
        return false;
    }

    // Success, connection closes
    return true;
}


Records Table::Fetch(const fieldNames& _retrieveFields, const fields& _searchFields, const values& _searchValues) const {

    // Open Connection
    Connection db = Connection(dbPath, SQLITE_OPEN_READONLY);

    std::string sql = "select ";

    for (const fieldName& field : _retrieveFields) {
        if (field == _retrieveFields.back())
            sql += (field);
        else
            sql += (field + ", ");
    }

    sql += " from " + tableName;

    if (!_searchFields.empty())
        sql += " where ";

    for (int f = 0; f < _searchFields.size(); f++) {
        const field& field = _searchFields[f];
        const value& value = _searchValues[f];

        if (field.second == Types::like) {
            sql += ("( " + field.first + " like '" + value + "' || '%' )");
        }
        else if (field.second == Types::list) {
            sql += ("( " + field.first += " like '" + value += ",%' or " + field.first += " like '%,"
                    + value += ",%' or " + field.first += " like '%," + value + "' )");
        }
        else if (field.second == Types::in) {
            // value should be predefined select statement
            sql += (field.first + " in " + value);
        }
        else {
            // == Types::exact
            sql += ("( " + field.first + " = '" + value + "' )");
        }


        if (field != _searchFields.back())
            sql += " and ";
    }

    sql += " limit " + std::to_string(maxReturn);

    if (tableName == "Lessons" || tableName == "ModuleGroups") printf("%s\n", sql.c_str());

    // Execute Query
    // TODO: ExecuteUnchecked is unsafe!
    if (db.ExecuteUnchecked(sql) != SQLITE_OK) {
        printf("ERROR FETCHING %s RECORDS: %s\n", tableName.c_str(), db.GetLatestError().second.c_str());
        printf("SQL: %s\n", sql.c_str());
        return {};
    }

    return db.GetRecords();
}

ModifiableRecords Table::FetchModifiable(const fieldNames& _retrieveFields, const fields& _searchFields, const values& _searchValues) const {

    // Retrieve standard records using parameters
    Records nonMod = Fetch(_retrieveFields, _searchFields, _searchValues);

    // Create Modifyable Records from the recieved records
    ModifiableRecords records {};
    for (const auto& record : nonMod) {
        records.emplace_back(*this, record);
    }

    return records;
}