//
// Created by cew05 on 05/04/2025.
//

#include "TimetableAPI.h"

bool Timetabling::Test::testDateFunctions()
{
    using namespace Time;

    QDateTime academicYear = getAcademicStart(nullptr);
    printf("Academic Year Start %s", academicYear.toString().toStdString().c_str());
    QDateTime date = QDateTime::fromString("11-09-2025", "dd-MM-yyyy");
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

    ModulePtr module, moduleTwo;

    {
        module = createModule("TestModule");
        printf("%s\n", (module == nullptr ? "Failed to create Module" : module->name().c_str()));

        module = removeModule(module->id());
        printf("%s\n", (module == nullptr ? "Failed to remove Module" : module->name().c_str()));
    }

    {
        module = createModule("MyTestModule");
        printf("%s\n", (module == nullptr ? "Failed to create Module" : module->name().c_str()));

        moduleTwo = getModule(module->id());
        bool res = moduleTwo->Set("name", "UpdatedModuleName");
        printf("Updated name %s\n", (res ? "Succeeded" : "Failed"));
        moduleTwo->PushUpdate();
    }

    dataBase = SQLiteInterface::timetable;

    return true;
}

bool Timetabling::Test::testGroupsFunctions()
{



    return true;
}
