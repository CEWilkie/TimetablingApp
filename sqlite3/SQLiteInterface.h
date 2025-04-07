//
// Created by cew05 on 30/11/2024.
//

#ifndef TIMETABLINGAPP_SQLITEINTERFACE_H
#define TIMETABLINGAPP_SQLITEINTERFACE_H

#include <vector>
#include <unordered_map>
#include <string>
#include <memory>

#include "vendor/sqlite3.h"

namespace SQLiteInterface {

    // Database Paths
    static const std::string users = "../databases/users.db";
    static const std::string timetable = "../databases/Timetabling.db";
    static const std::string timetableTest = "../databases/Timetabling-Test.db";

    // Used for input fields and searching
    enum class Types {
        numeric = 0x0001, integer, real, text, list, time,

        exact = 0x0100, like, listed, in,
    };
    using enum Types;

    // Typedef return types
    class Record;
    class ModifiableRecord;
    typedef std::vector<Record> Records;
    typedef std::vector<ModifiableRecord> ModifiableRecords;
    typedef std::unique_ptr<Record> RecordPtr;
    typedef std::unique_ptr<ModifiableRecord> ModifiableRecordPtr;

    /**
     *
     */

    class Table {
        public:
            typedef std::string fieldName;
            typedef std::pair<fieldName, Types> field;
            typedef std::vector<field> fields;
            typedef std::vector<fieldName> fieldNames;
            typedef std::vector<Types> fieldTypes;

            typedef std::string value;
            typedef std::vector<value> values;

            // Constructors
            Table(const std::string& _dbPath, const std::string& _tableName);
            ~Table() = default;

            // Functions for sqlite db interactions
            void SetMaxReturn(int _maxReturn = 100);
            void JoinTable(const Table& _table, bool _join);
            bool Create(values &_recordValues) const;
            bool Delete(int _recordID) const;
            bool Update(int _recordID, const fieldNames& _updateFields, const values& _newValues) const;
            Records Fetch(const fieldNames &_retrieveFields, const fields &_searchFields,
                          const values &_searchValues) const;
            ModifiableRecords FetchModifiable(const fieldNames &_retrieveFields, const fields &_searchFields,
                                              const values &_searchValues) const;

            // Data Retrieval
            [[nodiscard]] int GetIndexOfField(const fieldName& _field) const;

        protected:
            std::string dbPath;
            std::string tableName;

            fieldNames dataFieldNames;
            fieldTypes dataFieldTypes;
            std::unordered_map<std::string, int> fieldIndexes;
            int maxReturn = 100;

            std::vector<std::string> joinedTables {};
    };

    static Table STUDENT = Table(users, "Student");
    static Table STAFF = Table(users, "Staff");

    // Timetabling Tables
    static Table MODULES = Table(timetable, "Modules");
    static Table GROUPS = Table(timetable, "Groups");
    static Table MODULEGROUPS = Table(timetable, "ModuleGroups");
    static Table LESSONS = Table(timetable, "Lessons");

    /**
     *
     */

    class Record {
        protected:
            Table::fieldNames fieldNames;
            Table::values fieldValues;

            std::unordered_map<std::string, int> fieldIndexes {};

            int GetIndex(const Table::fieldName& _fieldName) const;

        public:
            Record() = default;
            Record(const Table::fieldNames& _fieldNames, const Table::values& _fieldValues);
            ~Record() = default;

            // Comparison
            bool operator==(const Record& _record) const;
            bool operator!=(const Record& _record) const;

            // Specific Data Retrieval
            const char* operator[] (const Table::fieldName& _fieldName) const;
            const char* operator[] (int _index) const;
            Table::value Get(const Table::fieldName& _fieldName) const;
            Table::value Get(int _index) const;

            // Data Retrieval
            [[nodiscard]] Table::fieldNames GetFields() const { return fieldNames; }
            [[nodiscard]] Table::values GetValues() const { return fieldValues; }
            [[nodiscard]] unsigned Size() const { return fieldNames.size(); }
    };


    /**
     *
     */

    class ModifiableRecord : public Record {
        protected:
            bool deleteRecord = false;
            bool oldData = false;
            const Table* table {};
            std::string tablename;
            std::string database;
            Table::fieldNames modifiableFields {};

            bool updateDelete();
            bool updateValues();

        public:
            ModifiableRecord() : Record() {}
            explicit ModifiableRecord(const Table& _table, const Record& _record) : Record(_record) {
                // takes in record data and what table the record is from
                table = &_table;
            }
            ModifiableRecord(const std::string& _tableName, const std::string& _databaseName, const Record& _record);
            static ModifiableRecordPtr makeUnique(const std::string& _tableName, const std::string& _databaseName, const Record& _record);

            // Data update functions
            Table::value Set(const Table::fieldName& _fieldName, const Table::value& _value);
            Table::value Set(int _index, const Table::value& _value);
            void MarkToDelete() { deleteRecord = true; oldData = true; };

            // Update Record in Table
            bool PushUpdate();

            [[nodiscard]] Table::fieldNames GetModifiableFields() const;
            [[nodiscard]] std::string sourceTable() const { return tablename; }
            [[nodiscard]] std::string sourceDatabase() const { return database; }
    };


    /*
     * Interface to simplify the usage of sqlite's functions/api.
     * Will automatically close the database connection once this class goes out of scope
     */

    class Connection {
        public:
            Connection(const std::string& _file, int _flags);
            ~Connection();

            // SQL Execution
            int executeChecked(const std::string& _function, const Table::values& _values);
            int executeChecked(const std::string& _function) { return executeChecked(_function, {}); }
            int executeUnchecked(const std::string& _function);

            [[nodiscard]] Records getRecords() const { return queryResults; };
            [[nodiscard]] std::pair<int, std::string> lastError();
            void printRecords() const;

        private:
            // Unchecked Execution callback functions for retrieving Records
            int parseResults(int _numCols, char** _colData, char** _colNames);
            static int fetchResults(void* _instance, int _numCols, char** _colData, char** _colNames);

            // Checked Execution components for preparing/executing statements
            int prepareStatement(const std::string& _sql);
            int executeStatement();

            // Database Connection
            int flags = SQLITE_OPEN_READONLY;
            std::string dbPath;
            sqlite3* db {nullptr};

            int openConnection();
            void closeConnection();

            sqlite3_stmt* currentStatement {nullptr};

            // Operation Results
            int sqlResult {SQLITE_OK};
            Records queryResults {};
            std::string errMsg {"no error"};

    };


}

#endif //TIMETABLINGAPP_SQLITEINTERFACE_H
