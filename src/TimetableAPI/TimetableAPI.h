//
// Created by cew05 on 05/04/2025.
//

#ifndef TIMETABLINGAPP_TIMETABLEAPI_H
#define TIMETABLINGAPP_TIMETABLEAPI_H

#include "SQLiteInterface.h"

namespace Timetabling
{
    using namespace SQLiteInterface;

    namespace Time {
        // defs
        static const time_t DAY_SECONDS = (60*60*24);

        // Time Comparisons
        double timeDifference(tm*, tm*);
        int daysDifference(tm*, tm*);
        bool withinDates(tm*, tm*, tm*);

        // Date normalisation and standardisation
        tm normaliseDate(const tm*);
        tm makeSafeDate(const tm*);

        // Academic Date Info
        tm getAcademicStart(const tm *_someDate);
        int getAcademicWeek(const tm*);
        tm getWeekStart(const tm*);
        tm getWeekStart(int, int);

        bool testDateFunctions();
        std::string getTimeString(const tm&);
    }

    namespace Modules {
        // Module Retrieval / Creation
        RecordPtr createModule(const std::string&);
        RecordPtr removeModule(int);
        ModifiableRecordPtr getModule(int);
        Records getModules();

        Records getStudentModules(int);
        Records getGroupModules(int);

        bool addModuleToGroup(int);
        bool removeModuleFromGroup(int);
    }

    namespace Groups {
        // Group Retrieval / Creation
        RecordPtr createGroup(const std::string&);
        RecordPtr removeGroup(int);
        ModifiableRecordPtr getGroup(int);
        Records getGroups();

        Records getGroupStudents(int);
        bool addStudentsToGroup(int, std::vector<int>);
        bool removeStudentsFromGroup(int, std::vector<int>);
    }


    namespace Account {
        std::string encryptStr(const std::string&);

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
