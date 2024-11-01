//
// Created by cew05 on 17/10/2024.
//

#ifndef TIMETABLINGAPP_ADMINHOMEWINDOW_H
#define TIMETABLINGAPP_ADMINHOMEWINDOW_H

#include <functional>

#include "BasicWindow.h"
#include "../ComplexWidgets/StatusTable.h"
#include "../../Timetabling/Module.h"
#include "../../Timetabling/Group.h"

/*
 * Add, edit, and delete modules.
2. Add, edit, and delete student groups.
3. Define and manage types of sessions (e.g., lectures, labs).
4. Register students and assign them to groups.
5. Register lecturers and assign them to modules and sessions.
6. Add, edit, and delete rooms (lecture halls, labs, etc.).
7. Create and update timetables by week number for each academic year (Week 1 to Week 53).
8. Search for timetable conflicts (Advanced Feature
 */

class AdminHomeWindow : public BasicWindow {
    private:
        // windows
        QLabel* welcomeLabel = new QLabel("System Status Overview", cwHomepage);
        QWidget* cwModulesPage = new QWidget(centralWidget);
        QWidget* cwGroupsPage = new QWidget(centralWidget);
        QWidget* cwConflictsPage = new QWidget(centralWidget);

        // Tables
        StatusTable<Module>* modulesTable = new StatusTable<Module>("Student Modules", [this] { return PopulateStudentModules(); });
        StatusTable<Group>* groupsTable = new StatusTable<Group>("Student Groups", [this] { return PopulateStudentGroups(); });
        StatusTable<int>* conflictsTable = new StatusTable<int>("Timetable Conflicts", [this] { return SearchForTimetableConflicts(); });

        //

        // Modules Page
        QGridLayout* modulesPageLayout = new QGridLayout(cwModulesPage);

        // Modules Page Edit Module
        BaseWidget* emBase = new BaseWidget();
        QLabel* emModuleLabel = new QLabel("Edit Module: No Module Selected", emBase->get());
        QLabel* emAddGroupLabel = new QLabel("Add Module to Group:", emBase->get());
        QComboBox* emGroupSelect = new QComboBox(emBase->get());
        QPushButton* emAddGroup = new QPushButton("+", emBase->get());

        QLabel* emCurrentModuleLead = new QLabel("Module Leader: No Module Selected", emBase->get());
        QLabel* emModuleLead = new QLabel("Set Module Leader:", emBase->get());
        QComboBox* emModuleLeaderOptions = new QComboBox(emBase->get());
        QPushButton* emSetModuleLead = new QPushButton("Set", emBase->get());
        QWidget* packingWidget = new QWidget(emBase->get());

        // Modules Page Create Module
        QLineEdit* moduleName = new QLineEdit(cwModulesPage);
        QPushButton* createModule = new QPushButton("Create Module", cwModulesPage);


        // Student Groups View
        QGridLayout* groupsPageLayout = new QGridLayout(cwGroupsPage);

        // Timetable Conflicts View
        QGridLayout* conflictsPageLayout = new QGridLayout(cwConflictsPage);

        // Functions to populate the homepage lists
        StatusList<Module> PopulateStudentModules();
        StatusList<Group> PopulateStudentGroups();
        StatusList<int> SearchForTimetableConflicts();

        // Functions to change the centralWidget to their respective view
        void Homepage() override;
        void ViewModules();
        void ViewGroups();
        void ViewConflicts();

    private slots:
        void EditModule();

    public:
        AdminHomeWindow();

};


#endif //TIMETABLINGAPP_ADMINHOMEWINDOW_H
