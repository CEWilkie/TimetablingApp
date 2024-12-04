//
// Created by cew05 on 04/12/2024.
//

#include "AdminHomeWindow.h"

using namespace SQLiteInterface;

void AdminHomeWindow::SetupTimetablePage() {
    // Populate Group Search
    Table::fieldNames fetch {"id", "groupName"};
    Records groups = GROUPS.Fetch(fetch, {}, {});

    // Add in "any" group
    groups.emplace_back(fetch, Table::values{"-1", "Any"});

    std::vector<std::string> labels {};
    for (const Record& record : groups)
        labels.emplace_back(record["groupName"]);

    ttpSearchGroup.GetInputWidget()->clear();
    ttpSearchGroup.GetInputWidget()->addItems(groups, labels);
    ttpSearchGroup.GetInputWidget()->setCurrentObject(groups.back());

    // Populate Modules Search
    fetch = {"id", "name"};
    Records modules = MODULES.Fetch(fetch, {}, {});

    // Add in "any" module
    modules.emplace_back(fetch, Table::values{"-1", "Any"});

    labels.clear();
    for (const Record& record : modules)
        labels.emplace_back(record["name"]);

    ttpSearchModule.GetInputWidget()->clear();
    ttpSearchModule.GetInputWidget()->addItems(modules, labels);
    ttpSearchModule.GetInputWidget()->setCurrentObject(modules.back());
}







void AdminHomeWindow::UpdateTimetable() {

    //Accumulate Warnings from search
    std::string searchIssues {};

    // Retrieve Inputs
    Record* groupPtr = ttpSearchGroup.GetInputWidget()->getCurrentObject();
    Record group = Record();
    if (groupPtr != nullptr)
        group = *groupPtr;

    Record* modulePtr = ttpSearchModule.GetInputWidget()->getCurrentObject();
    Record module = Record();
    if (modulePtr != nullptr)
        module = *modulePtr;

    std::string studentID = ttpSearchStudent.Text();
    std::string staffUserName = ttpSearchStaff.Text();
    std::string room = ttpSearchRoom.Text();
    std::string type = ttpSearchType.GetInputWidget()->currentText().toStdString();

    // Attempt to find id of staff with name
    Records staffRecords {};
    if (!staffUserName.empty()) {
        Table::fieldNames fetch {"id"};
        Table::fields search {{"accountOwner", Types::exact}};
        Table::values use {staffUserName};

        staffRecords = STAFF.Fetch(fetch, search, use);
        if (staffRecords.empty()) {
            staffRecords = {Record({"id"}, {"-1"})};
            searchIssues += "Staff Account UserName Not Recognised!\n";
        }
    }

    // Attempt to find id of student with id (expects full formatted N1234567)
    Records studentRecords {};
    if (!studentID.empty()) {
        Table::fieldNames fetch = {"groupID"};
        Table::fields search = {{"type", Types::exact}, {"id",   Types::exact}};
        Table::values use = {"N", "-1"};

        if (studentID.length() == (1+7)) {
            use = {{studentID[0]}, studentID.substr(1, std::string::npos)};
            studentRecords = STUDENT.Fetch(fetch, search, use);
        }
        else {
            searchIssues += "Student Account Type+ID Not Recognised! Should be format: 'N1234567'.\n";
        }
    }

    // Student input takes priority over group
    if (!studentRecords.empty()) {
        group = Record({"id"}, {studentRecords[0].Get("groupID")});
        ttpSearchGroup.GetInputWidget()->setCurrentIndex(ttpSearchGroup.GetInputWidget()->count() - 1);
    }

    // Attempt to find module which has given group, module if group, module not null
    Table::fieldNames fetch = {"id"};
    Table::fields search;
    Table::values use = {};

    if (module != Record() && module.Get("name") != "Any") {
        search.emplace_back("moduleID", Types::exact);
        use.emplace_back(module.Get("id"));
    }

    if (group != Record() && group.Get("groupName") != "Any") {
        search.emplace_back("groupID", Types::exact);
        use.emplace_back(group.Get("id"));
    }

    Records moduleGroups = MODULEGROUPS.Fetch(fetch, search, use);
    if (moduleGroups.empty() && !search.empty()) {
        printf("search not empty: %s", search.back().first.c_str());
        searchIssues += "Group <" + ttpSearchGroup.GetInputWidget()->currentText().toStdString()
                + "> Does Not Have Module <" + ttpSearchModule.GetInputWidget()->currentText().toStdString() + ">\n";
    }


    // Query Lessons Table for records
    fetch = {"id", "moduleGroupID", "room", "type", "tutorID", "startTime", "duration"};
    search = {{"type", Types::exact}};
    use = {type};

    if (!staffRecords.empty()) {
        search.emplace_back("tutorID", Types::exact);
        use.push_back(staffRecords[0].Get("id"));
    }

    // Module Groups
    search.emplace_back("moduleGroupID", Types::in);

    std::string mgIDList = "( ";
    for (const Record& mg : moduleGroups) {
        mgIDList += mg.Get("id");

        if (mg == moduleGroups.back())
            mgIDList += " )";
        else
            mgIDList += ", ";
    }

    if (moduleGroups.empty()) {
        use.emplace_back("( -1 )");
    }
    else
        use.push_back(mgIDList);


    if (!room.empty()) {
        search.emplace_back("room", Types::like);
        use.push_back(room);
    }

    Records lessonRecords = LESSONS.Fetch(fetch, search, use);

    std::vector<Lesson> lessons;
    for (const Record& lesson : lessonRecords) {
        lessons.emplace_back(lesson);
    }

    ttpTimetable.SetLessons(lessons);
    ttpTimetable.DisplayLessons();

    // Provide popup if any issues from user input occured
    if (!searchIssues.empty()){
        QMessageBox::StandardButton issueWarning;
        issueWarning = QMessageBox::information(
                spEditAccountBase->get(), "Issues Searching For Lessons", searchIssues.c_str());
    }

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