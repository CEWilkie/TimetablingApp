//
// Created by cew05 on 30/11/2024.
//

#ifndef TIMETABLINGAPP_SQLITEINTERFACE_H
#define TIMETABLINGAPP_SQLITEINTERFACE_H

#include <vector>
#include <unordered_map>
#include <string>
#include <memory>
#include <algorithm>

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

    /**
     *
     */

    class Record {
        public:
            typedef std::vector<std::string> Fields;
            typedef std::vector<std::string> Values;

            Record() = default;
            Record(const Fields& _fieldNames, const Values& _fieldValues);
            ~Record() = default;

            // Comparison
            bool operator==(const Record& _record) const;
            bool operator!=(const Record& _record) const;

            // Specific Data Retrieval
            const char* operator[] (const std::string& _fieldName) const;
            const char* operator[] (int _index) const;
            std::string Get(const std::string& _fieldName) const;
            std::string Get(int _index) const;

            // Data Retrieval
            [[nodiscard]] Fields GetFields() const { return fieldNames; }
            [[nodiscard]] Values GetValues() const { return fieldValues; }
            [[nodiscard]] unsigned Size() const { return fieldNames.size(); }

        protected:
            Fields fieldNames;
            Values fieldValues;

            std::unordered_map<std::string, int> fieldIndexes {};

            int GetIndex(const std::string& _fieldName) const;
    };


    /**
     *
     */

    class ModifiableRecord : public Record {
        public:
            ModifiableRecord() = default;
            explicit ModifiableRecord(const Record& _record, const std::string& _tableName, const std::string& _databaseName);
            ~ModifiableRecord();

            // Data update functions
            bool Set(const std::string& _fieldName, const std::string& _value);
            bool Set(int _index, const std::string& _value);
            void MarkToDelete();

            // Immediately Update Record in Table
            bool PushUpdate();

            [[nodiscard]] Fields GetModifiableFields() const;
            [[nodiscard]] std::string sourceTable() const { return tablename; }
            [[nodiscard]] std::string sourceDatabase() const { return database; }

            std::pair<int, std::string> getError();

            template<typename T>
            static std::vector<T> makeRecords(const std::vector<Record>& _records)
            {
                std::vector<T> casted {};
                std::for_each(_records.begin(), _records.end(), [&](const Record& r){
                    casted.push_back(T(r));
                });

                return casted;
            }

        protected:
            Fields modifiableFields {};
            bool deleteRecord = false;
            bool oldData = false;
            std::string tablename;
            std::string database;

            int err { SQLITE_OK };
            std::string errMsg;

            bool updateDelete();
            bool updateValues();
    };

    // Typedef return types
    typedef std::vector<Record> Records;
    typedef std::vector<ModifiableRecord> ModifiableRecords;
    typedef std::unique_ptr<Record> RecordPtr;
    typedef std::unique_ptr<ModifiableRecord> ModifiableRecordPtr;

    /*
     * Interface to simplify the usage of sqlite's functions/api.
     * Will automatically close the database connection once this class goes out of scope
     */

    class Connection {
        public:
            Connection(const std::string& _file, int _flags);
            ~Connection();

            // SQL Execution
            int executeChecked(const std::string& _function, const Record::Values& _values);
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

    /**
     * Const strings for Tables In Database
     */

    const std::string tblStudent = "Student";
    const std::string tblStaff = "Staff";

    const std::string tblGroup = "StudentGroup";
    const std::string tblStudentLinkGroup = "StudentGroupPair";
    const std::string tblModule = "Module";
    const std::string tblModuleLinkGroup = "ModuleGroupPair";
    const std::string tblModuleLinkStaff = "StaffModulePair";

    const std::string tblSession = "Session";
    const std::string tblSessionType = "SessionType";
    const std::string tblRoom = "Room";
    const std::string tblAttendance = "Attendance";
}

#endif //TIMETABLINGAPP_SQLITEINTERFACE_H
