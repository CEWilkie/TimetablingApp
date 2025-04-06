//
// Created by cew05 on 05/04/2025.
//

#ifndef TIMETABLINGAPP_TIMETABLEAPI_H
#define TIMETABLINGAPP_TIMETABLEAPI_H

#include "SQLiteInterface.h"

#include <format>

namespace Timetabling
{
    using namespace SQLiteInterface;

    template<typename ...Args>
    inline std::string formatStr(const std::string& fmt, Args... args) {
        return std::vformat(fmt, std::make_format_args(args...));
    }

    inline std::string dataBase = timetable;

    namespace Test {
        bool testDateFunctions();
        bool testModuleFunctions();
        bool testGroupsFunctions();
    }

    namespace Time {
        // defs
        static const time_t DAY_SECONDS = (60*60*24);

        // Time Comparisons
        double timeDifference(tm* _start, tm* _end);
        int daysDifference(tm* _start, tm* _end);
        bool withinDates(tm* _start, tm* _end, tm* _someDate);

        // Date normalisation and standardisation
        tm normaliseDate(const tm* _someDate);
        tm makeSafeDate(const tm* _someDate);

        // Academic Date Info
        tm getAcademicStart(const tm* _someDate);
        int getAcademicWeek(const tm* _someDate);
        tm getWeekStart(const tm* _someDate);
        tm getWeekStart(int _academicYearStart, int _academicWeek);

        std::string getTimeString(const tm& _someDate);
    }

    namespace Modules {
        // Module Retrieval / Creation
        RecordPtr createModule(const std::string& _moduleName);
        RecordPtr removeModule(int _id);
        ModifiableRecordPtr getModule(int _id);
        Records getModules();

        Records getStudentModules(int _studentID);
        Records getGroupModules(int _groupID);

        bool addModuleToGroup(const Record &_module, const Record &_group);
        bool removeModuleFromGroup(int _moduleID, int _groupID);
    }

    namespace Groups {
        // Group Retrieval / Creation
        RecordPtr createGroup(const std::string& _groupName);
        RecordPtr removeGroup(int _id);
        ModifiableRecordPtr getGroup(int _id);
        Records getGroups();

        Records getGroupStudents(int _groupID);
        bool addStudentsToGroup(std::vector<int> &_studentIDs, int _groupID);
        bool removeStudentsFromGroup(std::vector<int> &_studentIDs, int _groupID);
    }


    namespace Account {
        std::string encryptStr(const std::string& _someStr);

        ModifiableRecord getStudent(int _id);
        ModifiableRecord getStaff(int _id);

        ModifiableRecord studentAttemptLogin(int _id, const std::string& _rawPass);
        ModifiableRecord staffAttemptLogin(const std::string& _user, const std::string& _rawPass);

        Record registerStudent();

        enum class UserType {
            unset, staff, admin, student,
        };


        class User : ModifiableRecord {
            protected:
                UserType accountType {UserType::unset};

            public:
                User();
                ~User();

                // Retrieve Account Info
                [[nodiscard]] UserType type() const { return accountType; }
                [[nodiscard]] int id() const { return std::stoi((*this)["id"]); }
                [[nodiscard]] std::string owner() const { return (*this)["accountOwner"]; }
        };

        class Student : public User {
            public:
                Student();
                ~Student();

                static std::unique_ptr<Student> attemptLogin(std::string&, std::string&);
        };

        class Staff : public User {
            public:
                Staff();
                ~Staff();
        };
    }
}

#endif //TIMETABLINGAPP_TIMETABLEAPI_H
