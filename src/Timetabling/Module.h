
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

        friend class GroupModule;

    public:
        Module();

};

// TODO: global, move to _?
inline std::vector<std::unique_ptr<Module>> studentModules;

class GroupModule {
    private:
        Module* parentModule {};


    public:

};

typedef std::vector<GroupModule*> GroupModules;




/*
 * Retrieve the modules from the sql database
 */

inline void RetrieveModules() {
    SQLite sql;
    std::string databasePath = "../../databases/users.db";

    if (sql.OpenDatabase(databasePath, SQLITE_OPEN_READONLY) != SQLITE_OK) {
        auto e = sql.GetLatestError();
        printf("Failed to retrieve Modules from %s\n Return %d\n", e.second.c_str(), e.first);
    }

    sql.ExecuteUnchecked("create table Module()");
}



#endif //TIMETABLINGAPP_MODULE_H
