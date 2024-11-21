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
 * Student >- Group -< ModuleGroup >- Module
 */

class Group {
    private:
        std::string groupName {"Group_Name_Unset"};
        ttbl::moduleGroups moduleGroups {};

    public:
        Group() = default;

        [[nodiscard]] std::vector<Module*> GetModules() const;
};


#endif //TIMETABLINGAPP_GROUP_H
