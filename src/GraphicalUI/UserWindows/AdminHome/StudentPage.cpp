//
// Created by cew05 on 17/10/2024.
//

#include "AdminHomeWindow.h"

#include "../../../UserAccounts/Encryption.h"
#include "../../../UserAccounts/Student.h"

using namespace SQLiteInterface;

/**
 * STUDENT PAGE FUNCTIONALITY
 */

StatusList<ModifiableRecord> AdminHomeWindow::PopulateStudentList() {

    // Retrieve search values
    std::string idSearchString = spSearchID.Text();
    std::string studentType = spSearchType.GetInputWidget()->currentText().toStdString();

    // Query Student Table for records
    Table::fieldNames fetch {"type", "id", "name", "groupID"};
    Table::fields search {{"id", Types::like}, {"type", Types::exact}};
    Table::values use {idSearchString, studentType};

    ModifiableRecords records = STUDENT.FetchModifiable(fetch, search, use);

    // Create Statuses from Students
    StatusList<ModifiableRecord> recordList {};
    for (const auto& record : records) {
        std::string label = record.Get("type") + record["id"] + " | " + record["name"];
        recordList.push_back(std::make_unique<Status<ModifiableRecord>>(record, label));
    }

    return recordList;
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

    Table::fieldNames fields {"type", "name", "password"};
    Table::values values {{(char)toupper(userTypeInput[0])}, nameInput, EncryptString("password1")};

    if (STUDENT.Create(fields, values)) {
        studentAccountsTable.PopulateTable();
    }

    ClearSelection();
}


void AdminHomeWindow::EditAccount() {
    editingStudent = *studentAccountsTable.GetSelectedStatus()->GetObject();

    // Populate Edit Widgets with data from Student
    spChangeName.GetInputWidget()->setText(editingStudent["name"]);
    spChangeType.GetInputWidget()->setCurrentText(editingStudent["type"]);

    // Retrieve all groups
    Table::fieldNames fetch {"id", "groupName"};
    Records groupRecords = GROUPS.Fetch(fetch, {}, {});
    Record studentGroup;

    std::vector<std::string> groupNames {};
    for (const auto& group : groupRecords) {
        groupNames.emplace_back(group["groupName"]);

        // store copy if the user belongs to this group
        if (editingStudent.Get("groupID") == group.Get("id"))
            studentGroup = group;
    }

    // add groups into student group selection list
    spChangeGroup.GetInputWidget()->clear();
    spChangeGroup.GetInputWidget()->addItems(groupRecords, groupNames);

    if (studentGroup.GetValues().empty())
        spChangeGroup.GetInputWidget()->setCurrentIndex(-1);
    else
        spChangeGroup.GetInputWidget()->setCurrentObject(studentGroup);

    spCommitChanges->show();
    spDeleteAccount->show();
}


void AdminHomeWindow::ClearSelection() {
    editingStudent = ModifiableRecord();

    spChangeName.GetInputWidget()->setText("");
    spChangeGroup.GetInputWidget()->setCurrentIndex(-1);
    spChangeGroup.GetInputWidget()->clear();

    spCommitChanges->hide();
    spDeleteAccount->hide();
}


void AdminHomeWindow::UpdateStudentAccount() {
    if (editingStudent == ModifiableRecord()) return;

    // Retrieve inputs for new data
    std::string nameInput = spChangeName.Text();
    std::string userTypeInput = spChangeType.GetInputWidget()->currentText().toStdString();
    Record* group = spChangeGroup.GetInputWidget()->getCurrentObject();

    // Input Validation
    if (nameInput.empty()) {
        spChangeName.GetInputWidget()->setPlaceholderText("Student Name is required!");
        return;
    }

    std::string newGroupID = (group != nullptr) ? (*group)["id"] : "-1";

    // Update Student with new data
    editingStudent.Set("type", userTypeInput);
    editingStudent.Set("name", nameInput);
    editingStudent.Set("groupID", newGroupID);

    if (editingStudent.PushUpdate()) {
        studentAccountsTable.PopulateTable();
        editingStudent = ModifiableRecord();
    }

    ClearSelection();
}

void AdminHomeWindow::DeleteStudentAccount(void* _studentAccount) {
    if (_studentAccount != nullptr) {
        // priority goes to caller, not current selection
        editingStudent = *(ModifiableRecord*)_studentAccount;
    }
    else if (editingStudent == ModifiableRecord())
        return;

    std::string warning = "Are you sure you want to delete user account <" + editingStudent.Get("name") + ">?";

    // popup confirmation
    QMessageBox::StandardButton response;
    response = QMessageBox::question(spEditAccountBase->get(), "Careful!",
                                     warning.c_str());

    if (response != QMessageBox::Yes) return;

    // confirmation recieved, delete student account
    editingStudent.MarkToDelete();
    if (editingStudent.PushUpdate()) {
        studentAccountsTable.PopulateTable();
        editingStudent = ModifiableRecord();
    }

    ClearSelection();
}





/*
 * POPULATE STATUS TABLES
 */




StatusList<ModifiableRecord> AdminHomeWindow::PopulateStaffList() {
    StatusList<ModifiableRecord> staffList;

    return staffList;
}


StatusList<int> AdminHomeWindow::PopulateWarningsTable() {
    StatusList<int> sl {};

    return sl;
}
