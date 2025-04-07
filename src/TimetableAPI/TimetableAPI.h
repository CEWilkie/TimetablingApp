//
// Created by cew05 on 05/04/2025.
//

#ifndef TIMETABLINGAPP_TIMETABLEAPI_H
#define TIMETABLINGAPP_TIMETABLEAPI_H

#include "SQLiteInterface.h"
#include "Accounts/TtblAccountsAPI.h"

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
        ModifiableRecordPtr createModule(const std::string& _moduleName);
        RecordPtr removeModule(int _id);
        RecordPtr getModule(int _id);
        Records getModules();
        ModifiableRecordPtr getModifiable(const RecordPtr& _record);

        Records getStudentModules(int _studentID);
        Records getGroupModules(int _groupID);

        bool addModuleToGroup(const Record &_module, const Record &_group);
        bool removeModuleFromGroup(int _moduleID, int _groupID);
    }

    namespace Groups {
        // Group Retrieval / Creation
        ModifiableRecordPtr createGroup(const std::string& _groupName);
        RecordPtr removeGroup(int _id);
        RecordPtr getGroup(int _id);
        Records getGroups();
        ModifiableRecordPtr getModifiable(const RecordPtr& _record);

        Records getGroupStudents(int _groupID);
        bool addStudentsToGroup(std::vector<int> &_studentIDs, int _groupID);
        bool removeStudentsFromGroup(std::vector<int> &_studentIDs, int _groupID);
    }
}

#endif //TIMETABLINGAPP_TIMETABLEAPI_H
