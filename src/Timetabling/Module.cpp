//
// Created by cew05 on 11/10/2024.
//

#include "Module.h"

Module::Module(int _id, const std::string& _name, Staff* _moduleLeader) {
    id = _id;
    moduleName = _name;
    if (_moduleLeader != nullptr) moduleLeader = _moduleLeader->GetUserFullName();
}


bool Module::CreateModule(const std::string& _name, Staff* _moduleLeader) {
    // Create Module and add into database
    SQLite timetabling;
    if (timetabling.OpenDatabase(db::timetable, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB TIMETABLE: %s\n", timetabling.GetLatestError().second.c_str());
        return false;
    }

    std::string createModule = "insert into Modules (name, moduleLeaderID) values "
                               "('" + _name + "', -1)";

    // TODO: Execute Unchecked is unsafe

    if (timetabling.ExecuteUnchecked(createModule) != SQLITE_OK) {
        printf("FAILED TO CREATE MODULE: %s\n", timetabling.GetLatestError().second.c_str());
        return false;
    }

    // return success
    return true;
}

bool Module::UpdateModule(int _id, const std::string &_newName, Staff *_newLeader) {
    SQLite timetabling;
    if (timetabling.OpenDatabase(db::timetable, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB TIMETABLE: %s\n", timetabling.GetLatestError().second.c_str());
        return false;
    }

    std::string updateModule = "update Modules set name = '" + _newName + "', moduleLeaderID = " + std::to_string(-1) +
            " where id = " + std::to_string(_id);

    // TODO: Execute Unchecked is unsafe
    if (timetabling.ExecuteUnchecked(updateModule) != SQLITE_OK) {
        printf("FAILED TO UPDATE MODULE: %s\n", timetabling.GetLatestError().second.c_str());
        return false;
    }

    return true;
}

bool Module::DeleteModule(int _id) {
    SQLite timetabling;
    if (timetabling.OpenDatabase(db::timetable, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB TIMETABLE: %s\n", timetabling.GetLatestError().second.c_str());
        return false;
    }

    std::string deleteModule = "delete from Modules where id = " + std::to_string(_id);

    // TODO: Execute Unchecked is unsafe
    if (timetabling.ExecuteUnchecked(deleteModule) != SQLITE_OK) {
        printf("FAILED TO DELETE MODULE: %s\n", timetabling.GetLatestError().second.c_str());
        return false;
    }

    return true;
}

Module::list Module::FetchModules(const std::string &_searchName, Staff* _searchLeader, Group* _searchGroup, int _maxReturn) {
    SQLite timetabling;
    if (timetabling.OpenDatabase(db::timetable, SQLITE_OPEN_READONLY) != SQLITE_OK) {
        printf("FAILED TO OPEN DB TIMETABLE: %s\n", timetabling.GetLatestError().second.c_str());
        return {};
    }

    std::string queryModules = "select id, name from Modules where name like '" + _searchName + "' || '%'";

    if (_searchGroup != nullptr) {
        queryModules += " and id in (select moduleID from ModuleGroups where groupID = "
                + std::to_string(_searchGroup->GetID()) + ")";
    }

    // TODO: Execute Unchecked is unsafe
    if (timetabling.ExecuteUnchecked(queryModules) != SQLITE_OK) {
        printf("FAILED TO CREATE MODULE: %s\n", timetabling.GetLatestError().second.c_str());
        return {};
    }

    // Give warning about high limit value -> could cause issues with data stores if putting into StatusList
    if (_maxReturn > 100) printf("Warning: High Modules Return Limit");

    // ensure minimum of 1 maxReturn
    _maxReturn = std::max(_maxReturn, 1);

    Module::list modules {};
    for (const auto& record : timetabling.GetRecords()) {
        modules.emplace_back(std::stoi(record.columnData[0]), record.columnData[1], nullptr);

        _maxReturn--;
        if (_maxReturn <= 0) break;
    }

    return modules;
}


std::unique_ptr<Module> Module::FetchModule(int _id) {
    SQLite timetabling;
    if (timetabling.OpenDatabase(db::timetable, SQLITE_OPEN_READONLY) != SQLITE_OK) {
        printf("FAILED TO OPEN DB TIMETABLE: %s\n", timetabling.GetLatestError().second.c_str());
        return nullptr;
    }

    std::string queryModules = "select id, name from Modules where id = " + std::to_string(_id);

    // TODO: Execute Unchecked is unsafe
    if (timetabling.ExecuteUnchecked(queryModules) != SQLITE_OK) {
        printf("FAILED TO CREATE MODULE: %s\n", timetabling.GetLatestError().second.c_str());
        return nullptr;
    }

    SQLiteRecord record = timetabling.GetRecords()[0];

    Module m = Module(std::stoi(record.columnData[0]), record.columnData[1], nullptr);
    return std::make_unique<Module>(m);
}



ModuleGroup::ModuleGroup(int _id, int _moduleID, int _groupID) {
    id = _id;
    moduleID = _moduleID;
    groupID = _groupID;
}


std::unique_ptr<ModuleGroup> ModuleGroup::FetchModuleGroup(int _id) {
    SQLite timetabling;
    if (timetabling.OpenDatabase(db::timetable, SQLITE_OPEN_READONLY) != SQLITE_OK) {
        printf("FAILED TO OPEN DB TIMETABLE: %s\n", timetabling.GetLatestError().second.c_str());
        return nullptr;
    }

    std::string queryModuleGroups = "select id, name from Modules where id = " + std::to_string(_id);

    // TODO: Execute Unchecked is unsafe
    if (timetabling.ExecuteUnchecked(queryModuleGroups) != SQLITE_OK) {
        printf("FAILED TO CREATE MODULE: %s\n", timetabling.GetLatestError().second.c_str());
        return nullptr;
    }

    SQLiteRecord record = timetabling.GetRecords()[0];

    ModuleGroup mg = ModuleGroup(std::stoi(record.columnData[0]), std::stoi(record.columnData[0]),
                                 std::stoi(record.columnData[0]));
    return std::make_unique<ModuleGroup>(mg);
}