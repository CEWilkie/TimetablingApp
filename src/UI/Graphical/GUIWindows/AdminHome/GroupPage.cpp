//
// Created by cew05 on 04/12/2024.
//

#include "AdminHomeWindow.h"

using namespace SQLiteInterface;
using namespace Timetabling::Groups;
using namespace Timetabling::Modules;

/**
 * GROUP PAGE FUNCTIONALITY
 */

StatusList<Group> AdminHomeWindow::PopulateStudentGroups() {
    std::string searchName = gpSearchName.Text();

    // Query Groups Table for records
    Groups groups = getGroups();

    StatusList<Group> slGroups {};
    for (auto& group : groups) {
        slGroups.push_back(std::make_unique<Status<Group>>(group, group.name()));
    }

    return slGroups;
}

StatusList<Module> AdminHomeWindow::FetchGroupModules() {
    if (editingGroup == nullptr) return {};

    // Query Modules Table for records
    Modules modules = getGroupModules(editingGroup->id());
    StatusList<Module> slModules {};
    for (Module& module : modules) {
        slModules.push_back(std::make_unique<Status<Module>>(module, module.name()));
    }

    return slModules;
}

void AdminHomeWindow::AddGroupModule() {
    if (editingGroup == nullptr) return;

    Module module = *gpAddModuleSelect.GetInputWidget()->getCurrentObject();

    // Create ModuleGroup for Group + Module if doesnt already exist
    addModuleToGroup(module, *editingGroup);
}

void AdminHomeWindow::RemoveGroupModule(void* _module) {
    if (editingGroup == nullptr) return;

    if (_module == nullptr) return;
    Module module = *(Module*)_module;

    removeModule(module.id());
}

void AdminHomeWindow::CreateGroup() {

    // Retrieve inputs
    std::string groupName = gpCreateName.Text();

    createGroup(groupName);
}

void AdminHomeWindow::EditGroup() {
    editingGroup = groupsTable.GetSelectedStatus()->GetObject();

    gpChangeName.GetInputWidget()->setText(editingGroup->name().c_str());
    gpModulesList.PopulateTable();

    // Get Group modules + names
    Modules modules = getGroupModules(editingGroup->id());
    std::vector<std::string> moduleNames;
    for (auto& module : modules) moduleNames.push_back(module.name());

    gpAddModuleSelect.GetInputWidget()->clear();
    gpAddModuleSelect.GetInputWidget()->addItems(modules, moduleNames);

    gpCommitChanges->show();
    gpDeleteGroup->show();
}

void AdminHomeWindow::ClearGroupSelection() {
    editingGroup = nullptr;

    gpChangeName.GetInputWidget()->setText("");
    gpModulesList.ClearTable();

    gpAddModuleSelect.GetInputWidget()->clear();
    gpModulesList.ClearTable();

    gpCommitChanges->hide();
    gpDeleteGroup->hide();
}

void AdminHomeWindow::UpdateGroup() {
    if (editingGroup == nullptr) return;

    // Retrieve inputs
    std::string newName = gpChangeName.Text();

    // Validate Inputs
    if (newName.empty()) {
        gpChangeName.GetInputWidget()->setPlaceholderText("Group Name is Required!");
        return;
    }

    editingGroup->setName(newName);
    if (editingGroup->PushUpdate()) {
        groupsTable.PopulateTable();
        editingGroup = nullptr;
    }

    ClearSelection();
}

void AdminHomeWindow::DeleteGroup(void* _group) {
    if (_group != nullptr) {
        // Caller takes priority
        editingGroup = (Group*)_group;
    }
    else if (editingGroup == nullptr)
        return;

    std::string warning = "Are you sure you want to delete Group <" + editingGroup->name() + ">?";

    // popup confirmation
    QMessageBox::StandardButton response;
    response = QMessageBox::question(spEditAccountBase, "Careful!",warning.c_str());

    if (response != QMessageBox::Yes) return;

    editingGroup->MarkToDelete();
    if (editingGroup->PushUpdate()) {
        groupsTable.PopulateTable();
        editingGroup = nullptr;
    }

    ClearSelection();
}