//
// Created by cew05 on 11/10/2024.
//

#ifndef TIMETABLINGAPP_GROUP_H
#define TIMETABLINGAPP_GROUP_H

#include <memory>

#include "Module.h"

// Predef
class Teacher;
class Session;

/*
 * Student -< Group -< Modules
 */

class Group {
    private:
        std::string groupName {"Group_Name_Unset"};
        GroupModules modules {};
        std::vector<Teacher*> groupTeachers {};
        std::vector<Session*> groupSessions {};

    public:
        Group() = default;

        [[nodiscard]] GroupModules GetModules() const;
};


#endif //TIMETABLINGAPP_GROUP_H
