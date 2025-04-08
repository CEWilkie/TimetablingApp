//
// Created by cew05 on 01/12/2024.
//

#include <algorithm>
#include "SQLiteInterface.h"

using namespace SQLiteInterface;

Record::Record(const Fields&_fieldNames, const Values& _fieldValues) {
    fieldNames = _fieldNames;
    fieldValues = _fieldValues;

    int index = 0;
    for (const auto& field : fieldNames) {
        fieldIndexes[field] = index;
        index++;
    }
}

int Record::GetIndex(const std::string& _fieldName) const {
    if (fieldIndexes.count(_fieldName) == 0) return -1;

    else return fieldIndexes.at(_fieldName);
}



bool Record::operator==(const SQLiteInterface::Record& _record) const {
    if (_record.fieldValues.size() != fieldValues.size()) return false;

    return std::all_of(fieldNames.begin(), fieldNames.end(), [&](const std::string& field){
        return Get(field) == _record.Get(field);
    });
}

bool Record::operator!=(const SQLiteInterface::Record &_record) const {
    return !(*this == _record);
}

const char* Record::operator[](const std::string& _fieldName) const {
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

std::string Record::Get(const std::string& _fieldName) const {
    int index = GetIndex(_fieldName);
    return Get(index);
}


std::string Record::Get(int _index) const {
    // bad index input, no field
    if (_index < 0 || _index >= fieldValues.size()) return "";

    // fetch value from index and return. This field may be empty ("")
    // whenever data in table is null
    return fieldValues[_index];
}