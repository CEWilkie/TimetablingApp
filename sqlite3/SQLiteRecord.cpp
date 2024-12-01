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

std::string Record::Get(const std::string &_field) const {

    // bad field input, no value
    if (fieldIndexes.count(_field) == 0) return "";

    // fetch value from index and return. This field may be empty
    int index = fieldIndexes.at(_field);
    return fieldValues[index];
}