//
// Created by cew05 on 30/11/2024.
//

#ifndef TIMETABLINGAPP_SQLITEINTERFACE_H
#define TIMETABLINGAPP_SQLITEINTERFACE_H

#include <vector>
#include <unordered_map>
#include <string>

#include "vendor/sqlite3.h"

namespace SQLiteInterface {

    // Database Paths
    typedef std::string dbPath;
    static const std::string users = "../databases/users.db";
    static const std::string timetable = "../databases/Timetabling.db";

    // Used for input fields and searching
    enum class Types {
        numeric = 0x0001, integer, real, text, list,

        exact = 0x0100, like, listed, in,
    };

    class Record;
    class ModifiableRecord;
    typedef std::vector<Record> Records;
    typedef std::vector<ModifiableRecord> ModifiableRecords;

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
            Table(const dbPath& _dbPath, const std::string& _tableName);
            ~Table() = default;

            // Functions for sqlite db interactions
            void SetMaxReturn(int _maxReturn = 100);
            void JoinTable(const Table& _table, bool _join);
            bool Create(const fieldNames &_recordFields, const values &_recordValues) const;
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

            fields dataFields;
            fieldNames dataFieldNames;
            std::unordered_map<std::string, int> fieldIndexes;
            int maxReturn = 100;

            std::vector<std::string> joinedTables {};
    };

    // Users Tables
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

        public:
            ModifiableRecord() : Record() {}
            explicit ModifiableRecord(const Table& _table, const Record& _record) : Record(_record) {
                // takes in record data and what table the record is from
                table = &_table;
            }

            // Data update functions
            Table::value Set(const Table::fieldName& _fieldName, const Table::value& _value);
            Table::value Set(int _index, const Table::value& _value);
            void MarkToDelete() { deleteRecord = true; oldData = true; };

            // Update Record in Table
            bool PushUpdate();

    };


    /*
     * Interface to simplify the usage of sqlite's functions/api.
     * Will automatically close the database connection once this class goes out of scope
     */

    class Connection {
        private:
            sqlite3* db {nullptr};
            int flags = SQLITE_OPEN_READONLY;

            std::string errMsg {"no error"};
            int sqlResult {SQLITE_OK};

            // Operation Results
            Records queryResults {};

            int Update(int _numCols, char** _colData, char** _colNames);
            static int FetchResults(void* _instance, int _numCols, char** _colData, char** _colNames);

        public:
            Connection();
            ~Connection();

            // Connect to Database
            Connection(const std::string& _file, int _flags);
            int OpenDatabase(const std::string& _file, int _flags);
            int AttachDatabase(const std::string& _file, const std::string& _databaseName);

            // SQL Execution
            int ExecuteUnchecked(const std::string& _function);
            int Execute(const std::string& _function, const std::vector<Types> &_retrieveTypes,
                        const std::vector<Types>& _argTypes, const std::vector<std::string>& _argStrings);

            void OutputResults() const;
            [[nodiscard]] std::pair<int, std::string> GetLatestError();

            [[nodiscard]] Records GetRecords() const {return queryResults; };
            [[nodiscard]] std::vector<std::vector<std::string>> GetRecordValuesFor(const std::vector<std::string>& _columns) const;
    };




}

#endif //TIMETABLINGAPP_SQLITEINTERFACE_H
