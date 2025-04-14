//
// Created by cew05 on 04/12/2024.
//

#include "AdminHomeWindow.h"

using namespace SQLiteInterface;
using namespace Timetabling::Modules;

/**
 * MODULE PAGE FUNCTIONALITY
 */

StatusList<Module> AdminHomeWindow::PopulateStudentModules() {
    // Retrieve inputs
    std::string searchName = mpSearchName.Text();

    // Query Student Table for records
    Modules modules = getModules();

    StatusList<Module> slModules {};
    for (Module& module : modules) {
        slModules.push_back(std::make_unique<Status<Module>>(module, module.name()));
    }

    return slModules;
}


void AdminHomeWindow::CreateModule() {

    // Retrieve inputs
    std::string moduleName = mpCreateName.Text();

    // Input Validation
    if (moduleName.empty()) {
        mpCreateName.GetInputWidget()->setPlaceholderText("Module Name is required!");
        return;
    }

    createModule(moduleName);
}

void AdminHomeWindow::EditModule() {
    editingModule = modulesTable.GetSelectedStatus()->GetObject();

    mpChangeName.GetInputWidget()->setText(editingModule->name().c_str());
    mpCommitChanges->show();
    mpDeleteModule->show();
}

void AdminHomeWindow::ClearModuleSelection() {
    editingModule = nullptr;

    mpChangeName.GetInputWidget()->setText("");
    mpChangeLeader.GetInputWidget()->setText("");

    mpCommitChanges->hide();
    mpDeleteModule->hide();
}

void AdminHomeWindow::UpdateModule() {
    if (editingModule == nullptr) return;

    // retrieve inputs
    std::string newName = mpChangeName.Text();
    std::string newLeaderStr = mpChangeLeader.Text();

    // Validate inputs
    if (newName.empty()) {
        mpChangeName.GetInputWidget()->setPlaceholderText("Module Name is required!");
        return;
    }

    editingModule->setName(newName);
    if (editingModule->PushUpdate()) {
        modulesTable.PopulateTable();
        editingModule = nullptr;
    }

    ClearModuleSelection();
}

void AdminHomeWindow::DeleteModule(void* _module) {
    if (_module != nullptr) {
        // Caller takes priority
        editingModule = (Module*)_module;
    }
    else if (editingModule == nullptr)
        return;

    std::string warning = "Are you sure you want to delete module <" + editingModule->name() + ">?";

    // popup confirmation
    QMessageBox::StandardButton response;
    response = QMessageBox::question(mpEditModuleBase, "Careful!",warning.c_str());

    if (response != QMessageBox::Yes) return;

    editingModule->MarkToDelete();
    if (editingModule->PushUpdate()) {
        modulesTable.PopulateTable();
        editingModule = nullptr;
    }

    ClearSelection();
}
