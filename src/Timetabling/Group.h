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
        int id {-1};
        std::string groupName {"Group_Name_Unset"};
        ttbl::moduleGroups moduleGroups {};

    public:
        Group(int _id, const std::string& _name);

        // Get Group Info
        [[nodiscard]] std::string GetName() const { return groupName; }
        [[nodiscard]] int GetID() const { return id; }
        [[nodiscard]] std::vector<Module*> GetModules() const;

        // Group Management
        typedef std::vector<Group> list;
        static bool CreateGroup(const std::string& _groupName);
        static bool DeleteGroup(int _id);
        static bool UpdateGroup(int _id, const std::string& _newGroupName);
        static list FetchGroups(const std::string& _searchName, int _maxReturn = 100);
};


#endif //TIMETABLINGAPP_GROUP_H
