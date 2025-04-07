//
// Created by cew05 on 01/12/2024.
//

#include <algorithm>
#include "SQLiteInterface.h"

using namespace SQLiteInterface;

Record::Record(const Table::fieldNames &_fieldNames, const Table::values &_fieldValues) {
    fieldNames = _fieldNames;
    fieldValues = _fieldValues;

    int index = 0;
    for (const auto& field : fieldNames) {
        fieldIndexes[field] = index;
        index++;
    }
}

int Record::GetIndex(const Table::fieldName &_fieldName) const {
    if (fieldIndexes.count(_fieldName) == 0) return -1;

    else return fieldIndexes.at(_fieldName);
}



bool Record::operator==(const SQLiteInterface::Record &_record) const {
    if (_record.fieldValues.size() != fieldValues.size()) return false;

    return std::all_of(fieldNames.begin(), fieldNames.end(), [&](const Table::fieldName& field){
        return Get(field) == _record.Get(field);
    });
}

bool Record::operator!=(const SQLiteInterface::Record &_record) const {
    return !(*this == _record);
}

const char* Record::operator[](const Table::fieldName &_fieldName) const {
    int index = GetIndex(_fieldName);
    return (*this)[index];
}

const char* Record::operator[](int _index) const {
    // bad index input, no field
    if (_index < 0 || _index >= fieldValues.size()) return "";

    // fetch value from index and return. This field may be empty ("")
    // whenever data in table is null
    return fieldValues[_index].c_str();
}

Table::value Record::Get(const Table::fieldName &_fieldName) const {
    int index = GetIndex(_fieldName);
    return Get(index);
}


Table::value Record::Get(int _index) const {
    // bad index input, no field
    if (_index < 0 || _index >= fieldValues.size()) return "";

    // fetch value from index and return. This field may be empty ("")
    // whenever data in table is null
    return fieldValues[_index];
}








ModifiableRecord::ModifiableRecord(const std::string &_tableName, const std::string &_databaseName,
                                   const SQLiteInterface::Record &_record) : Record(_record)
{
    tablename = _tableName;
    database = _databaseName;

    for (const auto& field : fieldNames)
        if (field != "id") modifiableFields.push_back(field);
}


ModifiableRecordPtr ModifiableRecord::makeUnique(const std::string &_tableName, const std::string &_databaseName,
                                                 const SQLiteInterface::Record &_record)
{
    ModifiableRecord record = ModifiableRecord(_tableName, _databaseName, _record);
    return std::make_unique<ModifiableRecord>(record);
}


Table::value ModifiableRecord::Set(const Table::fieldName &_fieldName, const Table::value &_value) {
    int index = GetIndex(_fieldName);
    return Set(index, _value);
}


Table::value ModifiableRecord::Set(int _index, const Table::value &_value) {
    // bad index input, no field
    if (_index < 0 || _index >= fieldValues.size()) return "";

    // Fetch current field value
    Table::value old = (*this)[_index];

    // prevent editing of id field
    if (old == (*this)["id"]) return old;

    // update field
    fieldValues[_index] = _value;
    oldData = true;

    // return old value
    return old;
}

bool ModifiableRecord::updateDelete()
{
    std::string sql = "delete from " + tablename + " where id = " + Get("id");

    Connection c = Connection(database, SQLITE_OPEN_READWRITE);
    int res = c.executeChecked(sql, {});
    if (res != SQLITE_OK)
        printf("Failed to push deletion. Cause: %s\n", c.lastError().second.c_str());

    return (res == SQLITE_OK);
}

bool ModifiableRecord::updateValues()
{
    std::string sql = "update " + tablename + " set ";

    Table::values modifiedValues {};
    for (const auto& field : modifiableFields) {
        sql += (field + " = ?");
        if (field != fieldNames.back()) sql += ", ";

        modifiedValues.push_back(Get(field));
    }

    sql += " where id = " + Get("id");

    Connection c = Connection(database, SQLITE_OPEN_READWRITE);
    int res = c.executeChecked(sql, modifiedValues);
    if (res != SQLITE_OK)
        printf("Failed to push update. Cause: %s\n", c.lastError().second.c_str());

    return (res == SQLITE_OK);
}


bool ModifiableRecord::PushUpdate() {

    // field "id" is required for the Record to locate itself in the database
    // and update its values correctly.
    if (GetIndex("id") == -1) return false;

    // if there are no updates to be made, early return
    if (!oldData) return true;

    // Either update or delete the record
    bool res = (deleteRecord ? updateDelete() : updateValues());
    return res;
}

Table::fieldNames ModifiableRecord::GetModifiableFields() const
{
    return modifiableFields;
}