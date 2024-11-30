//
// Created by cew05 on 11/10/2024.
//

#ifndef TIMETABLINGAPP_GROUP_H
#define TIMETABLINGAPP_GROUP_H

#include <memory>

#include "Module.h"

class Module;

class Group {
    private:
        int id {-1};
        std::string groupName {"Group_Name_Unset"};

    public:
        Group(int _id, const std::string& _name);

        bool operator==(const Group& _groupRight) {
            return id == _groupRight.id;
        }

        // Get Group Info
        [[nodiscard]] std::string GetName() const { return groupName; }
        [[nodiscard]] int GetID() const { return id; }

        // Group Management
        typedef std::vector<Group> list;
        static bool CreateGroup(const std::string& _groupName);
        static bool DeleteGroup(int _id);
        static bool UpdateGroup(int _id, const std::string& _newGroupName);
        static bool UpdateGroupModules(const Group& _group, const Module& _module, bool _add = true);
        static list FetchGroups(const std::string& _searchName, int _searchID = -1, int _maxReturn = 100);
};


#endif //TIMETABLINGAPP_GROUP_H
