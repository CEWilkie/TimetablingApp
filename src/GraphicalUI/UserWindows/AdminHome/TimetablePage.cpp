//
// Created by cew05 on 04/12/2024.
//

#include "AdminHomeWindow.h"

#include "../../../UserAccounts/Staff.h"
#include "../../../UserAccounts/Student.h"

using namespace SQLiteInterface;

void AdminHomeWindow::SetupTimetablePage() {
    // Populate Group Search
}







void AdminHomeWindow::UpdateTimetable() {

    // Retrieve Inputs
    Record* group = ttpSearchGroup.GetInputWidget()->getCurrentObject();
    Record* module = ttpSearchModule.GetInputWidget()->getCurrentObject();
    Student* student {};
    Staff* staff {};

    std::string studentID = ttpSearchStudent.Text();
    std::string staffStr = ttpSearchStaff.Text();

    // Query Lessons Table for records
    Table::fieldNames fetch {"id", "moduleGroupID", "room", "type", "startTime", "duration"};
    Table::fields search {};
    Table::values use {};

    Records lessonRecords = LESSONS.Fetch(fetch, {}, {});

    std::vector<Lesson> lessons;
    for (const Record& lesson : lessonRecords) {
        lessons.emplace_back(lesson);
    }

    ttpTimetable.SetLessons(lessons);
    ttpTimetable.DisplayLessons();
}


void AdminHomeWindow::CreateLesson() {

    // Retrieve inputs
    Record* group = ttpCreateGroup.GetInputWidget()->getCurrentObject();
    Record* module = ttpCreateModule.GetInputWidget()->getCurrentObject();
    std::string room = ttpCreateRoom.Text();
    std::string type = ttpCreateType.GetInputWidget()->currentText().toStdString();
    QDate date = ttpCreateDay.GetInputWidget()->selectedDate();
    QTime time = ttpCreateStartTime.GetInputWidget()->time();
    QTime duration = ttpCreateDuration.GetInputWidget()->time();

    if (group == nullptr) {
        ttpCreateGroup.GetInputWidget()->setPlaceholderText("A Group is Required!");
        return;
    }

    if (module == nullptr) {
        ttpCreateModule.GetInputWidget()->setPlaceholderText("A Module is Required!");
        return;
    }

    if (room.empty()) {
        ttpCreateRoom.GetInputWidget()->setPlaceholderText("Please Add a Room!");
        return;
    }

    if (duration == QTime(0,0)) {
        printf("unsuitable time");
        return;
    }

    // Fetch modulegroup
    Table::fieldNames fetch {"id"};
    Table::fields search {{"moduleID", Types::exact}, {"groupID", Types::exact}};
    Table::values use {module->Get("id"), group->Get("id")};

    Records moduleRecords = MODULEGROUPS.Fetch(fetch, search, use);

    // Ensure modulegroup exists
    if (moduleRecords.empty()) {
        printf("group does not have that module");
        return;
    }

    // Parse datetime, duration from inputs
    QDateTime startTime(date, time);
    std::string startTimeStr = startTime.toString("dd-MM-yyyy hh:mm").toStdString();
    std::string durationStr = duration.toString("hh:mm").toStdString();

    // Create Lesson
    Table::fieldNames fields {"moduleGroupID", "type", "room", "startTime", "duration"};
    Table::values values {moduleRecords[0]["id"], type, room, startTimeStr, durationStr};

    if (LESSONS.Create(fields, values)) {
        UpdateTimetable();
    }
}


void AdminHomeWindow::UpdateDropdowns() {

    // Query Groups Table for records
    Table::fieldNames fetch {"id", "groupName"};
    Records groupRecords = GROUPS.Fetch(fetch, {}, {});

    std::vector<std::string> groupNames {};
    for (const Record& group : groupRecords) {
        groupNames.emplace_back(group["groupName"]);
    }
    ttpCreateGroup.GetInputWidget()->addItems(groupRecords, groupNames);

    // Query Modules table for records
    fetch = {"id", "name", "moduleLeaderID"};
    Records moduleRecords = MODULES.Fetch(fetch, {}, {});

    std::vector<std::string> moduleNames {};
    for (const Record& module : moduleRecords) {
        moduleNames.emplace_back(module["name"]);
    }
    ttpCreateModule.GetInputWidget()->addItems(moduleRecords, moduleNames);
}