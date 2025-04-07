//
// Created by cew05 on 05/04/2025.
//

#include <ctime>
#include "TimetableAPI.h"



bool Timetabling::Test::testDateFunctions()
{
    using namespace Time;

    tm academicYear = getAcademicStart(nullptr);
    printf("Academic Year Start %s", asctime(&academicYear));
    tm date = tm{0,0,0,15,9,125};
    academicYear = getAcademicStart(&date);
    printf("Academic Year is %s", getTimeString(academicYear).c_str());


    int week = getAcademicWeek(nullptr);
    printf("This academic week is %d\n", week);

    return true;
}

bool Timetabling::Test::testModuleFunctions()
{
    using namespace Modules;

    dataBase = SQLiteInterface::timetableTest;

    RecordPtr moduleRecord;
    ModifiableRecordPtr modiModuleRecord;

    {
        moduleRecord = createModule("TestModule");
        printf("%s\n", (moduleRecord == nullptr ? "Failed to create Module" : (*moduleRecord)["name"]));

        moduleRecord = removeModule(std::stoi((*moduleRecord)["id"]));
        printf("%s\n", (moduleRecord == nullptr ? "Failed to remove Module" : (*moduleRecord)["name"]));
    }

    {
        moduleRecord = createModule("MyTestModule");
        printf("%s\n", (moduleRecord == nullptr ? "Failed to create Module" : (*moduleRecord)["name"]));

        moduleRecord = getModule(std::stoi((*moduleRecord)["id"]));
        modiModuleRecord = getModifiable(moduleRecord);
        std::string val = modiModuleRecord->Set("name", "UpdatedModuleName");
        printf("Updated from: %s\n", val.c_str());
        modiModuleRecord->PushUpdate();
    }

    dataBase = SQLiteInterface::timetable;

    return true;
}

bool Timetabling::Test::testGroupsFunctions()
{



    return true;
}
