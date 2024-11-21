
//
// Created by cew05 on 11/10/2024.
//

#ifndef TIMETABLINGAPP_MODULE_H
#define TIMETABLINGAPP_MODULE_H

#include <string>
#include <vector>
#include <memory>

#include "../../sqlite3/SQLiteActor.h"

class Module {
    public:
        std::string moduleName {"Module_Name_Unset"};
        std::string moduleLeader {"Peter Blanchfield"};
        std::vector<std::string> moduleTeachers {moduleLeader};

        friend class ModuleGroup;

    public:
        Module();

};

// TODO: global, move to _?
inline std::vector<std::unique_ptr<Module>> studentModules;






class ModuleGroup {
    private:
        Module* parentModule {};
        std::string moduleGroupName {"MODULE_GROUP_NAME_UNSET"};

    public:


        [[nodiscard]] Module* GetParentModule() const { return parentModule; };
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
