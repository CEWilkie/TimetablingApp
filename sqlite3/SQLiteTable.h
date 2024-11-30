//
// Created by cew05 on 30/11/2024.
//

#ifndef TIMETABLINGAPP_SQLITETABLE_H
#define TIMETABLINGAPP_SQLITETABLE_H

#include <vector>
#include <unordered_map>
#include "SQLiteActor.h"

class SQLiteTable {
    public:
        enum class types {
            numeric, text, list
        };

    protected:
        typedef std::vector<std::string> fieldNames;
        typedef std::vector<std::pair<std::string, types>> fields;
        typedef std::vector<std::string> values;
        typedef std::vector<types> fieldTypes;


        std::string dbPath;
        std::string name;

        fields dataFields;
        fieldNames dataFieldNames;
        std::unordered_map<std::string, int> fieldIndexes;

    public:
        SQLiteTable(const std::string& _dbPath, const fields& _fields);

        [[nodiscard]] std::string GetDBPath() const { return dbPath; }
        [[nodiscard]] std::string GetName() const { return name; }

        // Data Fields
        [[nodiscard]] fieldNames GetFieldNames() const { return dataFieldNames; }
        [[nodiscard]] fields GetFields() const { return dataFields; }
        [[nodiscard]] types GetFieldType(const std::string& _field) const { return dataFields[fieldIndexes.at(_field)].second; }
};

#endif //TIMETABLINGAPP_SQLITETABLE_H
