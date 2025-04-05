//
// Created by cew05 on 05/04/2025.
//

#include <ctime>
#include "TimetableAPI.h"

bool Timetabling::Time::testDateFunctions() {

    tm academicYear = getAcademicStart(nullptr);
    printf("Academic Year Start %s", asctime(&academicYear));
    tm date = tm{0,0,0,15,9,125};
    academicYear = getAcademicStart(&date);
    printf("Academic Year is %s", getTimeString(academicYear).c_str());


    int week = getAcademicWeek(nullptr);
    printf("This academic week is %d", week);

    return true;
}