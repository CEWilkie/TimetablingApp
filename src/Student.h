//
// Created by cew05 on 10/10/2024.
//

#ifndef TIMETABLINGAPP_STUDENT_H
#define TIMETABLINGAPP_STUDENT_H

#include <string>
#include <vector>

#include "Timetabling/Group.h"

/*
 * Student User Capabilities (Core Features):
1. View timetables.
2. Search timetables by week number, module name, room, and lecturer (Advanced Feature).
3. Export the timetable to CSV/Excel file (Advanced Feature).
 */

class Student {
    public:
        int id {1189434};
        std::string name {"Student McStudent"};
        std::vector<Group*> groups {};
        double attendance {100.0}; // lim to 0->100

    public:
        Student();
        ~Student() = default;

        

};


#endif //TIMETABLINGAPP_STUDENT_H
