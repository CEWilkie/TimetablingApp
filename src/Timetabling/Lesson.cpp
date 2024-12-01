//
// Created by cew05 on 21/11/2024.
//

#include <iomanip>

#include "Lesson.h"

Lesson::Lesson(const Module& _module, const Group& _group, const std::string &_room, const std::string &_type,
                             const std::string &_startDateTime, const Lesson::duration &_duration) {
    module = std::make_shared<Module>(_module);
    group = std::make_shared<Group>(_group);
    room = _room;
    type = _type;

    std::istringstream dateStream(_startDateTime);
    dateStream >> std::get_time(&startTime, "%d-%m-%Y %H:%M");

    length = _duration;
    while (length[1] >= 60) {
        //if for whatever reason the user gives a number of mins more than 60, properly convert to hours
        length[0]++;
        length[1] -= 60;
    }
}

bool Lesson::CreateLesson(const Lesson& _lesson) {
    SQLite timetabling;
    if (timetabling.OpenDatabase(db::timetable, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB TIMETABLE: %s\n", timetabling.GetLatestError().second.c_str());
        return false;
    }

    char startTimeStr[90], endTimeStr[90];
    Lesson::timeslot timeslot = _lesson.GetTimeslot();
    strftime(startTimeStr, 90, "%d-%m-%Y %H:%M", &timeslot.first);

    tm endTime = timeslot.first;
    endTime.tm_hour += timeslot.second[0];
    endTime.tm_min += timeslot.second[1];

    strftime(endTimeStr, 90, "%d-%m-%Y %H:%M", &endTime);

    std::string createLesson = "insert into Lessons (moduleGroupID, type, room, startTime, endTime) values ("
                               "(select id from ModuleGroups where groupID = " + std::to_string(_lesson.GetGroup()->GetID()) + "), "
                               "'" + _lesson.GetType() + "', '" + _lesson.GetRoom() + "', '" + startTimeStr + "', '" + endTimeStr + "')";

    // TODO: Execute Unchecked is unsafe
    if (timetabling.ExecuteUnchecked(createLesson) != SQLITE_OK) {
        printf("FAILED TO DELETE MODULE: %s\n", timetabling.GetLatestError().second.c_str());
        return false;
    }

    return true;
}

bool Lesson::DeleteLesson(int _id) {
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

bool Lesson::UpdateLesson(int _id, const std::string &_newName, Staff *_newLeader) {
    SQLite timetabling;
    if (timetabling.OpenDatabase(db::timetable, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB TIMETABLE: %s\n", timetabling.GetLatestError().second.c_str());
        return false;
    }

    return true;
}

Lesson::list Lesson::FetchLessons(Group* _searchGroup, Module* _searchModule, Student* _searchStudent, Staff* _searchStaff, int _maxReturn) {
    SQLite timetabling;
    if (timetabling.OpenDatabase(db::timetable, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB TIMETABLE: %s\n", timetabling.GetLatestError().second.c_str());
        return {};
    }

    std::string queryLessons = "select moduleGroupID, room, type, startTime, endTime from Lessons";
    if (_searchGroup != nullptr || _searchModule != nullptr  || _searchStudent != nullptr || _searchStaff != nullptr)
        queryLessons += " where ";

    bool needAnd = false;

    if (_searchGroup != nullptr && _searchModule != nullptr) {
        queryLessons += "moduleGroupID in (select moduleGroupID from ModuleGroups where"
                        " groupID = " + std::to_string(_searchGroup->GetID()) +
                        " and moduleID = "+ std::to_string(_searchModule->GetID()) + ")";
        needAnd = true;
    }

    else if (_searchGroup != nullptr) {
        queryLessons += "moduleGroupID in (select moduleGroupID from ModuleGroups where"
                        " groupID = " + std::to_string(_searchGroup->GetID()) + ")";
        needAnd = true;
    }

    else if (_searchModule != nullptr) {
        queryLessons += "moduleGroupID in (select moduleGroupID from ModuleGroups where"
                        " moduleID = " + std::to_string(_searchModule->GetID()) + ")";
        needAnd = true;
    }

    if (_searchStudent != nullptr) {
        int groupID;
        if (_searchStudent->GetGroup() != nullptr) {
            groupID = _searchStudent->GetGroup()->GetID();
            if (needAnd) queryLessons += " and ";

            queryLessons += "moduleGroupID in (select moduleGroupID from moduleGroups where"
                            " groupID = " + std::to_string(groupID) + ")";

        }
    }

    // TODO: Execute Unchecked is unsafe
    if (timetabling.ExecuteUnchecked(queryLessons) != SQLITE_OK) {
        printf("FAILED TO DELETE MODULE: %s\n", timetabling.GetLatestError().second.c_str());
        return {};
    }

    list lessons;
    for (const auto& record : timetabling.GetRecords()) {

        // Retrieve parent module, group from moduleGroup
        auto moduleGroup = ModuleGroup::FetchModuleGroup(std::stoi(record.columnData[0]));
        auto module = Module::FetchModule(moduleGroup->GetModuleID());
        auto group = Group::FetchGroups("", moduleGroup->GetGroupID())[0];

        // parse time, duration from start, endTime
        tm startTime {}, endTime {};
        std::istringstream dateTimeStream(record.columnData[3]);
        dateTimeStream >> std::get_time(&startTime, "%d-%m-%Y %H:%M");
        printf("start: %s\n", record.columnData[3].c_str());

        dateTimeStream = std::istringstream(record.columnData[4]);
        dateTimeStream >> std::get_time(&endTime, "%d-%m-%Y %H:%M");
        printf("end: %s\n", record.columnData[4].c_str());

        // seconds into hours + mins
        auto duration = difftime(mktime(&endTime), mktime(&startTime));
        double hours = duration / (60*60.0);
        double mins = (hours - int(hours)) * 60.0;
        Lesson::duration d = {int(hours), int(mins)};

        printf("duration: %d %d\n", d[0], d[1]);

        lessons.emplace_back(*module, group, record.columnData[1], record.columnData[2], record.columnData[3], d);
    }

    return lessons;
}