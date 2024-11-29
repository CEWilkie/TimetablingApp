//
// Created by cew05 on 11/10/2024.
//

#include "Group.h"

Group::Group(int _id, const std::string &_name) {
    id = _id;
    groupName = _name;
}

std::vector<Module*> Group::GetModules() const {
    std::vector<Module*> modules;
    for (auto& gm : moduleGroups) {
        modules.push_back(gm->GetParentModule());
    }
    return modules;
}

bool Group::CreateGroup(const std::string& _groupName) {

    SQLite timetabling;
    if (timetabling.OpenDatabase(db::timetable, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB TIMETABLE: %s\n", timetabling.GetLatestError().second.c_str());
        return false;
    }

    std::string createGroup = "insert into Groups (groupName) values "
                               "('" + _groupName + "')";

    // TODO: Execute Unchecked is unsafe

    if (timetabling.ExecuteUnchecked(createGroup) != SQLITE_OK) {
        printf("FAILED TO CREATE GROUP: %s\n", timetabling.GetLatestError().second.c_str());
        return false;
    }

    // return success
    return true;
}

bool Group::DeleteGroup(int _id) {

    SQLite timetabling;
    if (timetabling.OpenDatabase(db::timetable, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB TIMETABLE: %s\n", timetabling.GetLatestError().second.c_str());
        return false;
    }

    std::string deleteGroup = "delete from Groups where id = " + std::to_string(_id);

    // TODO: Execute Unchecked is unsafe

    if (timetabling.ExecuteUnchecked(deleteGroup) != SQLITE_OK) {
        printf("FAILED TO DELETE GROUP: %s\n", timetabling.GetLatestError().second.c_str());
        return false;
    }

    // return success
    return true;
}

bool Group::UpdateGroup(int _id, const std::string& _newGroupName) {

    SQLite timetabling;
    if (timetabling.OpenDatabase(db::timetable, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB TIMETABLE: %s\n", timetabling.GetLatestError().second.c_str());
        return false;
    }

    std::string updateGroup = "update Groups set groupName = '" + _newGroupName +
            "' where id = " + std::to_string(_id);

    // TODO: Execute Unchecked is unsafe

    if (timetabling.ExecuteUnchecked(updateGroup) != SQLITE_OK) {
        printf("FAILED TO CREATE GROUP: %s\n", timetabling.GetLatestError().second.c_str());
        return false;
    }

    // return success
    return true;
}

Group::list Group::FetchGroups(const std::string& _searchName, int _maxReturn) {
    SQLite timetabling;
    if (timetabling.OpenDatabase(db::timetable, SQLITE_OPEN_READONLY) != SQLITE_OK) {
        printf("FAILED TO OPEN DB TIMETABLE: %s\n", timetabling.GetLatestError().second.c_str());
        return {};
    }

    std::string queryGroups = "select id, groupName from Groups where groupName like '" + _searchName + "' || '%'";

    // TODO: Execute Unchecked is unsafe
    if (timetabling.ExecuteUnchecked(queryGroups) != SQLITE_OK) {
        printf("FAILED TO CREATE GROUP: %s\n", timetabling.GetLatestError().second.c_str());
        return {};
    }

    // Give warning about high limit value -> could cause issues with data stores if putting into StatusList
    if (_maxReturn > 100) printf("Warning: High Groups Return Limit");

    // ensure minimum of 1 maxReturn
    _maxReturn = std::max(_maxReturn, 1);

    Group::list groups {};
    for (const auto& record : timetabling.GetRecords()) {
        groups.emplace_back(std::stoi(record.columnData[0]), record.columnData[1]);

        _maxReturn--;
        if (_maxReturn <= 0) break;
    }

    return groups;
}