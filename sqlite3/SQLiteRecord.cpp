//
// Created by cew05 on 01/12/2024.
//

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



Table::value Record::operator[](const Table::fieldName &_fieldName) const {
    int index = GetIndex(_fieldName);
    return operator[](index);
}



Table::value Record::operator[](int _index) const {
    // bad index input, no field
    if (_index < 0 || _index >= fieldValues.size()) return "";

    // fetch value from index and return. This field may be empty ("")
    // whenever data in table is null
    return fieldValues[_index];
}



Table::value ModifiableRecord::operator()(const Table::fieldName &_fieldName, const Table::value &_value) {
    int index = GetIndex(_fieldName);
    return operator()(index, _value);
}


Table::value ModifiableRecord::operator()(int _index, const Table::value &_value) {
    // bad index input, no field
    if (_index < 0 || _index >= fieldValues.size()) return "";

    // Fetch current field value
    Table::value old = operator[](_index);

    // prevent editing of id field
    if (old == operator[]("id")) return old;

    // update field
    fieldValues[_index] = _value;
    oldData = true;

    // return old value
    return old;
}


bool ModifiableRecord::PushUpdate() {

    // field "id" is required for the Record to locate itself in the database
    // and update its values correctly.
    if (GetIndex("id") == -1) return false;

    // if there are no updates to be made, early return
    if (!oldData) return true;

    return table->Update(std::stoi(operator[]("id")), fieldNames, fieldValues);
}