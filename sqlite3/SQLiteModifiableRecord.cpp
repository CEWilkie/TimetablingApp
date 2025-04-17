//
// Created by cew05 on 08/04/2025.
//

#include "SQLiteInterface.h"

using namespace SQLiteInterface;

ModifiableRecord::ModifiableRecord(const Record& _record, const std::string& _tableName, const std::string& _databaseName) : Record(_record)
{
    tablename = _tableName;
    database = _databaseName;

    for (const auto& field : fieldNames)
        if (field != "id") modifiableFields.push_back(field);
}

ModifiableRecord::~ModifiableRecord() = default;

bool ModifiableRecord::Set(const std::string& _fieldName, const std::string& _value) {
    int index = GetIndex(_fieldName);
    if (index == -1)
    {
        err = SQLITE_FAIL;
        errMsg = "Field " + _fieldName + " does not exist in this record";
        return false;
    }

    return Set(index, _value);
}


bool ModifiableRecord::Set(int _index, const std::string& _value) {
    // bad index input, no field
    if (_index < 0 || _index >= fieldValues.size())
    {
        err = SQLITE_FAIL;
        errMsg = "Provided index out of bounds for this record";
        return false;
    }

    // Fetch current field value
    std::string old = (*this)[_index];

    // prevent editing of id field
    if (old == (*this)["id"])
    {
        err = SQLITE_FAIL;
        errMsg = "Cannot alter record id";
        return false;
    }

    // update field
    fieldValues[_index] = _value;
    oldData = true;
    return true;
}

void ModifiableRecord::MarkToDelete()
{
    oldData = true;
    deleteRecord = true;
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

    Values modifiedValues {};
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

std::pair<int, std::string> ModifiableRecord::getError()
{
    return {err, errMsg};
}

Record::Fields ModifiableRecord::GetModifiableFields() const
{
    return modifiableFields;
}