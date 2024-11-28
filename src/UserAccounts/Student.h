//
// Created by cew05 on 10/10/2024.
//

#ifndef TIMETABLINGAPP_STUDENT_H
#define TIMETABLINGAPP_STUDENT_H

#include <string>
#include <vector>

#include "UserAccount.h"
#include "../Timetabling/Group.h"

/*
 * Student User Capabilities (Core Features):
1. View timetables.
2. Search timetables by week number, module name, room, and lecturer (Advanced Feature).
3. Export the timetable to CSV/Excel file (Advanced Feature).
 */

class Student : public UserAccount {
    private:
        std::string fullName {"STUDENT_NAME_UNSET"};
        char studentType {'n'};
        int studentID {0};
        Group* group {};
        double attendance {100.0}; // lim to 0->100

    public:
        Student(const std::string& _id, const std::string& _name);
        ~Student() = default;

        // Student Group
        void SetGroup(Group* _studentGroup) { group = _studentGroup; };
        [[nodiscard]] Group* GetGroup() const { return group; }

        // Student Modules
        [[nodiscard]] ttbl::modules GetModules() const { return group->GetModules(); }

};



#endif //TIMETABLINGAPP_STUDENT_H
