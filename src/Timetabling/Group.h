//
// Created by cew05 on 11/10/2024.
//

#ifndef TIMETABLINGAPP_GROUP_H
#define TIMETABLINGAPP_GROUP_H

#include "Module.h"

// Predef
class Module;
class Teacher;
class Session;

/*
 * Student -< Group -< Modules
 */

class Group {
    private:
        std::string groupName {"Group_Name_Unset"};
        std::vector<Module*> modules {};
        std::vector<Teacher*> groupTeachers {};
        std::vector<Session*> groupSessions {};

    public:


};


#endif //TIMETABLINGAPP_GROUP_H
