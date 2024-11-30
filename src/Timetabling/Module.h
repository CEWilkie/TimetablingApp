
//
// Created by cew05 on 11/10/2024.
//

#ifndef TIMETABLINGAPP_MODULE_H
#define TIMETABLINGAPP_MODULE_H

#include <string>
#include <vector>
#include <memory>

#include "../../sqlite3/SQLiteActor.h"
#include "../UserAccounts/Staff.h"
#include "Group.h"

class Group;

class Module {
    private:
        int id {-1};
        std::string moduleName {"Module_Name_Unset"};
        std::string moduleLeader {"Peter Blanchfield"};
        std::vector<std::string> moduleTeachers {moduleLeader};

        friend class ModuleGroup;

    public:
        Module(int _id, const std::string& _name, Staff* _moduleLeader);

        // Retrieve module info
        [[nodiscard]] int GetID() const { return id; }
        [[nodiscard]] std::string GetName() const { return moduleName; }
        [[nodiscard]] std::string GetLeader() const { return moduleLeader; }

        // Module Management
        typedef std::vector<Module> list;
        static bool CreateModule(const std::string& _name, Staff* _moduleLeader);
        static bool DeleteModule(int _id);
        static bool UpdateModule(int _id, const std::string& _newName, Staff* _newLeader);
        static list FetchModules(const std::string& _searchName, Staff* _searchLeader, Group* _searchGroup, int _maxReturn = 100);
        static std::unique_ptr<Module> FetchModule(int _id);
};


class ModuleGroup {
    private:
        int id;
        int moduleID;
        int groupID;

        std::string moduleGroupName {"MODULE_GROUP_NAME_UNSET"};

    public:
        ModuleGroup(int _id, int _moduleID, int _groupID);

        typedef std::vector<ModuleGroup> list;

        [[nodiscard]] int GetID() const { return id; }
        [[nodiscard]] int GetModuleID() const { return moduleID; };
        [[nodiscard]] int GetGroupID() const { return groupID; }

        static std::unique_ptr<ModuleGroup> FetchModuleGroup(int _id);
};






/*
 * Retrieve the modules from the sql database
 */

inline void RetrieveModules() {
    SQLite sql;
    std::string databasePath = "../databases/users.db";

    if (sql.OpenDatabase(databasePath, SQLITE_OPEN_READONLY) != SQLITE_OK) {
        auto e = sql.GetLatestError();
        printf("Failed to retrieve Modules from %s\n Return %d\n", e.second.c_str(), e.first);
    }

    sql.ExecuteUnchecked("create table Module()");
}




namespace ttbl {
    typedef std::vector<Module*> modules;
    typedef std::vector<ModuleGroup*> moduleGroups;
}



#endif //TIMETABLINGAPP_MODULE_H
