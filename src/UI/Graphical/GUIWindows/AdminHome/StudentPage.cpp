//
// Created by cew05 on 17/10/2024.
//

#include "AdminHomeWindow.h"

using namespace SQLiteInterface;
using namespace Timetabling::Accounts;
using namespace Timetabling::Groups;

/**
 * STUDENT PAGE FUNCTIONALITY
 */

StatusList<Student> AdminHomeWindow::PopulateStudentList() {

    // Retrieve search values
    std::string idSearchString = spSearchID.Text();
    std::string studentType = spSearchType.GetInputWidget()->currentText().toStdString();

    // Query Student Table for records
    Students students = getStudents();

    // Create Statuses from Students
    StatusList<Student> slStudents {};
    for (auto& student : students) {
        slStudents.push_back(std::make_unique<Status<Student>>(student, student.idStr()));
    }

    return slStudents;
}

void AdminHomeWindow::CreateStudentAccount() {

    // Retrieve new Student values from inputs
    std::string nameInput = spCreateName.Text();
    std::string userTypeInput = spCreateType.GetInputWidget()->currentText().toStdString();
    std::string userGroupInput = spCreateGroup.GetInputWidget()->currentText().toStdString();

    // Input validation
    if (nameInput.empty()) {
        spCreateName.GetInputWidget()->setPlaceholderText("Student Name is required!");
        return;
    }

    // Checks passed, create new Student Account into db with default password
    StudentPtr student = createStudent(userTypeInput[0], nameInput);

    // Add to group
    auto ids = std::vector<int>{student->id()};
    addStudentsToGroup(ids, std::stoi(userGroupInput));

    ClearSelection();
}


void AdminHomeWindow::EditAccount() {
    editingStudent = studentAccountsTable.GetSelectedStatus()->GetObject();

    // Populate Edit Widgets with data from Student
    spChangeName.GetInputWidget()->setText(editingStudent->accountOwner().c_str());
    spChangeType.GetInputWidget()->setCurrentText(QString(editingStudent->type()));

    // Retrieve all groups
    Groups groups = getGroups();
    std::vector<std::string> groupNames {};
    for (auto& group : groups) {
        groupNames.emplace_back(group["groupName"]);
    }

    // add groups into student group selection list
    spChangeGroup.GetInputWidget()->clear();
    spChangeGroup.GetInputWidget()->addItems(groups, groupNames);

    spCommitChanges->show();
    spDeleteAccount->show();
}


void AdminHomeWindow::ClearSelection() {
    editingStudent = nullptr;

    spChangeName.GetInputWidget()->setText("");
    spChangeGroup.GetInputWidget()->setCurrentIndex(-1);
    spChangeGroup.GetInputWidget()->clear();

    spCommitChanges->hide();
    spDeleteAccount->hide();
}


void AdminHomeWindow::UpdateStudentAccount() {
    if (editingStudent == nullptr) return;

    // Retrieve inputs for new data
    std::string nameInput = spChangeName.Text();
    std::string userTypeInput = spChangeType.GetInputWidget()->currentText().toStdString();
    Group* group = spChangeGroup.GetInputWidget()->getCurrentObject();

    // Input Validation
    if (nameInput.empty()) {
        spChangeName.GetInputWidget()->setPlaceholderText("Student Name is required!");
        return;
    }

    int newGroupID = (group != nullptr) ? group->id() : -1;

    // Update Student with new data
    editingStudent->setType(userTypeInput[0]);
    editingStudent->setOwner("name", nameInput);

    // Add student to group
    std::vector<int> ids = {editingStudent->id()};
    addStudentsToGroup(ids, newGroupID);

    if (editingStudent->pushUpdate()) {
        studentAccountsTable.PopulateTable();
        editingStudent = nullptr;
    }

    ClearSelection();
}

void AdminHomeWindow::DeleteStudentAccount(void* _studentAccount) {
    if (_studentAccount != nullptr) {
        // priority goes to caller, not current selection
        editingStudent = (Student*)_studentAccount;
    }
    else if (editingStudent == nullptr)
        return;

    std::string warning = "Are you sure you want to delete user account <" + editingStudent->idStr() + ">?";

    // popup confirmation
    QMessageBox::StandardButton response;
    response = QMessageBox::question(spEditAccountBase, "Careful!",
                                     warning.c_str());

    if (response != QMessageBox::Yes) return;

    // confirmation recieved, delete student account
    editingStudent->markToDelete();
    if (editingStudent->pushUpdate()) {
        studentAccountsTable.PopulateTable();
        editingStudent = nullptr;
    }

    ClearSelection();
}





/*
 * POPULATE STATUS TABLES
 */




StatusList<Staff> AdminHomeWindow::PopulateStaffList() {
    StatusList<Staff> staffList;

    return staffList;
}


StatusList<int> AdminHomeWindow::PopulateWarningsTable() {
    StatusList<int> sl {};

    return sl;
}
