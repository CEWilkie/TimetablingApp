//
// Created by cew05 on 04/12/2024.
//

#include "AdminHomeWindow.h"

using namespace SQLiteInterface;
using namespace Timetabling::Groups;
using namespace Timetabling::Modules;
using namespace Timetabling::Accounts;
using namespace Timetabling::Sessions;

void AdminHomeWindow::SetupTimetablePage() {
    // Populate Group Search
    Groups groups = getGroups();
    std::vector<std::string> labels {};
    for (Group& group : groups)
        labels.emplace_back(group.name());

    ttpSearchGroup.GetInputWidget()->clear();
    ttpSearchGroup.GetInputWidget()->addItems(groups, labels);
    ttpSearchGroup.GetInputWidget()->setCurrentObject(groups.back());

    // Populate Modules Search
    Modules modules = getModules();
    labels.clear();
    for (Module& module : modules)
        labels.emplace_back(module.name());

    ttpSearchModule.GetInputWidget()->clear();
    ttpSearchModule.GetInputWidget()->addItems(modules, labels);
    ttpSearchModule.GetInputWidget()->setCurrentObject(modules.back());
}







void AdminHomeWindow::UpdateTimetable() {

    //Accumulate Warnings from search
    std::string searchIssues {};

    // Retrieve Inputs
    Group* group = ttpSearchGroup.GetInputWidget()->getCurrentObject();

    Module* module = ttpSearchModule.GetInputWidget()->getCurrentObject();

    std::string studentID = ttpSearchStudent.Text();
    std::string staffUserName = ttpSearchStaff.Text();
    std::string room = ttpSearchRoom.Text();
    std::string type = ttpSearchType.GetInputWidget()->currentText().toStdString();

    // Attempt to find id of staff with name
    StaffPtr staff;
    if (!staffUserName.empty()) {
        staff = getStaff(staffUserName);
        if (staff == nullptr) {
            searchIssues += "Staff Account UserName Not Recognised!\n";
        }
    }

    // Attempt to find id of student with id
    StudentPtr student;
    if (!studentID.empty()) {
        student = getStudent(-1);

        if (student == nullptr) {
            searchIssues += "Student Account ID Not Recognised! Ensure format '1234567' is used.\n";
        }
    }

    // Provide popup if any issues from user input occured
    if (!searchIssues.empty()){
        QMessageBox popWarning;
        popWarning.setWindowTitle("Issue retrieving lessons");
        std::string bodyText = "Cause: " + searchIssues;
        popWarning.setText(bodyText.c_str());
        popWarning.exec();
    }

}


void AdminHomeWindow::CreateLesson() {

    // Retrieve inputs
    Group* group = ttpCreateGroup.GetInputWidget()->getCurrentObject();
    Module* module = ttpCreateModule.GetInputWidget()->getCurrentObject();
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
    Modules modules = getGroupModules(group->id());
    bool hasModule = std::any_of(modules.begin(), modules.end(), [&](auto& m){
        return m.id() == module->id();
    });

    // Ensure modulegroup exists
    if (modules.empty() || !hasModule) {
        printf("group does not have that module");
        return;
    }

    // Parse datetime, duration from inputs
    QDateTime startTime(date, time);

    // Create Lesson
//    createSession(module->id(), group->id(), -1, laboratory, -1, startTime, duration);
}


void AdminHomeWindow::EditLesson() {
    editingLesson = ttpTimetable.getSelectedLesson();
    if (editingLesson == nullptr)
        return ClearLessonSelection();

    // Hide Create Lesson View
    ttpCreateLessonBase->hide();
    ttpEditLessonBase->show();
}

void AdminHomeWindow::ClearLessonSelection() {
    editingLesson = nullptr;
    ttpCreateLessonBase->show();
    ttpEditLessonBase->hide();
}


void AdminHomeWindow::UpdateDropdowns() {

    // Query Groups Table for records
    Groups groups = getGroups();

    std::vector<std::string> groupNames {};
    for (Group& group : groups) {
        groupNames.emplace_back(group.name());
    }
    ttpCreateGroup.GetInputWidget()->addItems(groups, groupNames);

    // Query Modules table for records
    Modules modules = getModules();

    std::vector<std::string> moduleNames {};
    for (Module& module : modules) {
        moduleNames.emplace_back(module.name());
    }
    ttpCreateModule.GetInputWidget()->addItems(modules, moduleNames);
}