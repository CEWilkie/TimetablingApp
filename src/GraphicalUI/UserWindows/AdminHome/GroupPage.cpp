//
// Created by cew05 on 04/12/2024.
//

#include "AdminHomeWindow.h"

using namespace SQLiteInterface;

/**
 * GROUP PAGE FUNCTIONALITY
 */

StatusList<ModifiableRecord> AdminHomeWindow::PopulateStudentGroups() {
    std::string searchName = gpSearchName.Text();

    // Query Groups Table for records
    Table::fieldNames fetch {"id", "groupName"};
    ModifiableRecords records = GROUPS.FetchModifiable(fetch, {}, {});

    StatusList<ModifiableRecord> slGroups {};
    for (const auto& record : records) {
        slGroups.push_back(std::make_unique<Status<ModifiableRecord>>(record, record["groupName"]));
    }

    return slGroups;
}

StatusList<Record> AdminHomeWindow::FetchGroupModules() {
    if (editingGroup == ModifiableRecord()) return {};

    // Query Modules Table for records
    Table::fieldNames fetch {"id", "name", "moduleLeaderID"};
    Table::fields search {{"id", Types::in}};
    Table::values use {"(select moduleID from ModuleGroups where groupID = " + editingGroup.Get("id") + ")"};

    Records records = MODULES.Fetch(fetch, search, use);

    StatusList<Record> slRecords {};
    for (const Record& record : records) {
        slRecords.push_back(std::make_unique<Status<Record>>(record, record["name"]));
    }

    return slRecords;
}

void AdminHomeWindow::AddGroupModule() {
    if (editingGroup == ModifiableRecord()) return;

    Record* module = gpAddModuleSelect.GetInputWidget()->getCurrentObject();

    // Create ModuleGroup for Group + Module if doesnt already exist
    Table::fieldNames fields {"name", "groupID", "moduleID"};
    Table::values values {module->Get("name") + "_" + editingGroup["groupName"],
                          editingGroup.Get("id"), module->Get("id")};

    // TODO: fix: MODULEGROUP creation is immediate

    if (MODULEGROUPS.Create(fields, values)) {
        gpModulesList.PopulateTable();
    }
}

void AdminHomeWindow::RemoveGroupModule(void* _module) {
    if (editingGroup == ModifiableRecord()) return;

    if (_module == nullptr) return;
    auto* moduleRecord = (ModifiableRecord*)_module;

    // Fetch ModuleGroupID to remove
    Table::fieldNames fields {"id"};
    Table::fields search {{"moduleID", Types::exact}, {"groupID", Types::exact}};
    Table::values use {moduleRecord->Get("id"), editingGroup.Get("id")};

    ModifiableRecords moduleGroupRecords = MODULEGROUPS.FetchModifiable(fields, search, use);

    if (moduleGroupRecords.empty()) return;

    // TODO: fix: MODULEGROUP deletion is immediate

    // Remove Modulegroup
    moduleGroupRecords[0].MarkToDelete();
    if (moduleGroupRecords[0].PushUpdate()) {
        gpModulesList.PopulateTable();
    }
}

void AdminHomeWindow::CreateGroup() {

    // Retrieve inputs
    std::string groupName = gpCreateName.Text();

    // Input validation
    if (groupName.empty()) {
        gpCreateName.GetInputWidget()->setPlaceholderText("Group Name is Required!");
        return;
    }

    // Create new Group
    Table::fieldNames fields {"groupName"};
    Table::values values {groupName};

    if (GROUPS.Create(fields, values)) {
        groupsTable.PopulateTable();
    }
}

void AdminHomeWindow::EditGroup() {
    editingGroup = *groupsTable.GetSelectedStatus()->GetObject();

    gpChangeName.GetInputWidget()->setText(editingGroup["groupName"]);
    gpModulesList.PopulateTable();

    // Query Groups Table for records
    Table::fieldNames fetch {"id", "name", "moduleLeaderID"};
    Records moduleRecords = MODULES.Fetch(fetch, {}, {});

    std::vector<std::string> moduleNames {};
    for (const Record& module : moduleRecords) {
        moduleNames.emplace_back(module["name"]);
    }

    gpAddModuleSelect.GetInputWidget()->clear();
    gpAddModuleSelect.GetInputWidget()->addItems(moduleRecords, moduleNames);

    gpCommitChanges->show();
    gpDeleteGroup->show();
}

void AdminHomeWindow::ClearGroupSelection() {
    editingGroup = ModifiableRecord();

    gpChangeName.GetInputWidget()->setText("");
    gpModulesList.ClearTable();

    gpAddModuleSelect.GetInputWidget()->clear();
    gpModulesList.ClearTable();

    gpCommitChanges->hide();
    gpDeleteGroup->hide();
}

void AdminHomeWindow::UpdateGroup() {
    if (editingGroup == ModifiableRecord()) return;

    // Retrieve inputs
    std::string newName = gpChangeName.Text();

    // Validate Inputs
    if (newName.empty()) {
        gpChangeName.GetInputWidget()->setPlaceholderText("Group Name is Required!");
        return;
    }

    editingGroup.Set("groupName", newName);
    editingGroup.PushUpdate();
    if (editingGroup.PushUpdate()) {
        groupsTable.PopulateTable();
        editingGroup = ModifiableRecord();
    }

    ClearSelection();
}

void AdminHomeWindow::DeleteGroup(void* _group) {
    if (_group != nullptr) {
        // Caller takes priority
        editingGroup = *(ModifiableRecord*)_group;
    }
    else if (editingGroup == ModifiableRecord())
        return;

    std::string warning = "Are you sure you want to delete Group <" + editingGroup.Get("groupName") + ">?";

    // popup confirmation
    QMessageBox::StandardButton response;
    response = QMessageBox::question(spEditAccountBase->get(), "Careful!",
                                     warning.c_str());

    if (response != QMessageBox::Yes) return;

    editingGroup.MarkToDelete();
    if (editingGroup.PushUpdate()) {
        groupsTable.PopulateTable();
        editingGroup = ModifiableRecord();
    }

    ClearSelection();
}