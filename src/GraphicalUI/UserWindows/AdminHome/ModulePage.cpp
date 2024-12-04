//
// Created by cew05 on 04/12/2024.
//

#include "AdminHomeWindow.h"
#include "../../../UserAccounts/Staff.h"

using namespace SQLiteInterface;

/**
 * MODULE PAGE FUNCTIONALITY
 */

StatusList<ModifiableRecord> AdminHomeWindow::PopulateStudentModules() {
    // Retrieve inputs
    std::string searchName = mpSearchName.Text();

    // Input validation
    // ...

    // Query Student Table for records
    Table::fieldNames fetch {"id", "name", "moduleLeaderID"};
    ModifiableRecords records = MODULES.FetchModifiable(fetch, {}, {});

    StatusList<ModifiableRecord> slRecords {};
    for (const ModifiableRecord& record : records) {
        slRecords.push_back(std::make_unique<Status<ModifiableRecord>>(record, record["name"]));
    }

    return slRecords;
}


void AdminHomeWindow::CreateModule() {

    // Retrieve inputs
    std::string moduleName = mpCreateName.Text();
    Staff* moduleLeader {nullptr};

    // Input Validation
    if (moduleName.empty()) {
        mpCreateName.GetInputWidget()->setPlaceholderText("Module Name is required!");
        return;
    }

    // Create new Module
    Table::fieldNames fields {"name"};
    Table::values values {moduleName};

    if (MODULES.Create(fields, values)) {
        modulesTable.PopulateTable();
    }
}

void AdminHomeWindow::EditModule() {
    editingModule = *modulesTable.GetSelectedStatus()->GetObject();

    mpChangeName.GetInputWidget()->setText(editingModule["name"]);
    mpCommitChanges->show();
    mpDeleteModule->show();
}

void AdminHomeWindow::ClearModuleSelection() {
    editingModule = ModifiableRecord();

    mpChangeName.GetInputWidget()->setText("");
    mpChangeLeader.GetInputWidget()->setText("");

    mpCommitChanges->hide();
    mpDeleteModule->hide();
}

void AdminHomeWindow::UpdateModule() {
    if (editingModule == ModifiableRecord()) return;

    // retrieve inputs
    std::string newName = mpChangeName.Text();
    std::string newLeaderStr = mpChangeLeader.Text();

    // Validate inputs
    if (newName.empty()) {
        mpChangeName.GetInputWidget()->setPlaceholderText("Module Name is required!");
        return;
    }

    // TODO: get moduleLeader for module update
    Staff* newLeader {};

    Table::fieldNames fields {"name"};
    Table::values values {newName};

    editingModule.Set("name", newName);
    if (editingModule.PushUpdate()) {
        modulesTable.PopulateTable();
        editingModule = ModifiableRecord();
    }

    ClearModuleSelection();
}

void AdminHomeWindow::DeleteModule(void* _module) {
    if (_module != nullptr) {
        // Caller takes priority
        editingModule = *(ModifiableRecord*)_module;
    }
    else if (editingModule == ModifiableRecord())
        return;

    std::string warning = "Are you sure you want to delete module <" + editingModule.Get("name") + ">?";

    // popup confirmation
    QMessageBox::StandardButton response;
    response = QMessageBox::question(mpEditModuleBase->get(), "Careful!",
                                     warning.c_str());

    if (response != QMessageBox::Yes) return;

    editingModule.MarkToDelete();
    if (editingModule.PushUpdate()) {
        modulesTable.PopulateTable();
        editingModule = ModifiableRecord();
    }

    ClearSelection();
}
