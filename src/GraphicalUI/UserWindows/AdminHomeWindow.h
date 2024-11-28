//
// Created by cew05 on 17/10/2024.
//

#ifndef TIMETABLINGAPP_ADMINHOMEWINDOW_H
#define TIMETABLINGAPP_ADMINHOMEWINDOW_H

#include <functional>

#include "BasicWindow.h"
#include "../ComplexWidgets/StatusTable.h"
#include "../ComplexWidgets/PromptedInput.h"
#include "../../Timetabling/Module.h"
#include "../../Timetabling/Group.h"
#include "../../UserAccounts/Student.h"
#include "../../UserAccounts/Staff.h"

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

/*
 * WINDOWS:
 * OVERVIEW
 * page 1 : user accounts
 * page 2 : groups, modules, lessons
 * page 3 : system warnings
 *
 * STUDENT ACCOUNTS
 * STAFF ACCOUNTS
 * STUDENT GROUPS
 * STUDENT MODULES
 * TIMETABLE VIEW
 */



class AdminHomeWindow : public BasicWindow {
    private:
        // Tables
        StatusTable<Student> studentAccountsTable = StatusTable<Student>("Student Accounts", [this] { return PopulateStudentList(); });
        StatusTable<Staff> staffAccountsTable = StatusTable<Staff>("Staff Accounts", [this] { return PopulateStaffList(); });
        StatusTable<Module> modulesTable = StatusTable<Module>("Student Modules", [this] { return PopulateStudentModules(); });
        StatusTable<Group> groupsTable = StatusTable<Group>("Student Groups", [this] { return PopulateStudentGroups(); });
        StatusTable<int> warningsTable = StatusTable<int>("System Warnings", [this] { return PopulateWarningsTable(); });

        // System Overview Window / Homepage
        int page = 0;
        BaseWidget* homepageHeader = new BaseWidget(style::BASELABELLED, "System Overview");
        QPushButton* prevPage = new QPushButton("<", homepageHeader->get());
        QPushButton* nextPage = new QPushButton(">", homepageHeader->get());

    /*
     * STUDENT ACCOUNTS
     */

        // Student Accounts Page
        BaseWidget* cwStudentsPage = new BaseWidget();
        BaseWidget* spEditStudentBase = new BaseWidget(style::BASELABELLED, "Edit Student Account");
        BaseWidget* spCreateStudentBase = new BaseWidget(style::BASELABELLED, "Create New Student Account");
        BaseWidget* spStudentAccountSearch = new BaseWidget(style::BASELABELLED, "Search Accounts");

        // Search
        PromptedInput<QLineEdit> spSearchStudentID = PromptedInput<QLineEdit>("Search By ID:");
        PromptedInput<QComboBox> spSearchStudentGroup = PromptedInput<QComboBox>("Search By Group:", {"N", "T"});
        QPushButton* spSearchStudentsAccounts = new QPushButton("Search", spStudentAccountSearch->get());

        // Edit Account
        PromptedInput<QLineEdit> spChangeName = PromptedInput<QLineEdit>("Change Student Name:");
        PromptedInput<QComboBox> spChangeType = PromptedInput<QComboBox>("Change Student Type:", {"N", "T"});
        PromptedInput<QComboBox> spChangeGroup = PromptedInput<QComboBox>("Assigned Group:");
        QPushButton* spCommitChanges = new QPushButton(spEditStudentBase->get());

        // Create Account
        PromptedInput<QLineEdit> spStudentName = PromptedInput<QLineEdit>("Student Name:");
        PromptedInput<QComboBox> spStudentType = PromptedInput<QComboBox>("Student Type:", {"N", "T"});
        PromptedInput<QComboBox> spStudentGroup = PromptedInput<QComboBox>("Student Group:");
        QPushButton* spCreateAccount = new QPushButton("Create Account", spCreateStudentBase->get());

        // Functions
        StatusList<Student> PopulateStudentList();
        void CreateAccount();
        void UpdateAccount();
        void EditAccount();

    /*
     * STAFF ACCOUNTS
     */

        // Staff Accounts Page
        BaseWidget* cwStaffPage = new BaseWidget();

    /*
     * STUDENT GROUPS
     */

        // Student Groups Page
        BaseWidget* cwGroupsPage = new BaseWidget();

    /*
     * STUDENT MODULES
     */

        // Student Modules Page
        BaseWidget* cwModulesPage = new BaseWidget();

    /*
     * FULL TIMETABLE VIEW + SEARCH
     */

        // Timetable View + Edit Page
        BaseWidget* cwTimetablePage = new BaseWidget();



        // Modules Page Edit Module
        BaseWidget* emBase = new BaseWidget(style::BASE);
        QLabel* emAddGroupLabel = new QLabel("Add Module to Group:", emBase->get());
        QComboBox* emGroupSelect = new QComboBox(emBase->get());
        QPushButton* emAddGroup = new QPushButton("+", emBase->get());

        QLabel* emCurrentModuleLead = new QLabel("Module Leader: No Module Selected", emBase->get());
        QLabel* emModuleLead = new QLabel("Set Module Leader:", emBase->get());
        QComboBox* emModuleLeaderOptions = new QComboBox(emBase->get());
        QPushButton* emSetModuleLead = new QPushButton("Set", emBase->get());
        QWidget* packingWidget = new QWidget(emBase->get());

        // Modules Page Create Module
        QLineEdit* moduleName = new QLineEdit(cwModulesPage->get());
        QPushButton* createModule = new QPushButton("Create Module");

    /*
     * INTERNAL PRIVATE FUNCTIONS
     */

        // Functions to populate the homepage lists
        StatusList<Staff> PopulateStaffList();
        StatusList<Module> PopulateStudentModules();
        StatusList<Group> PopulateStudentGroups();
        StatusList<int> PopulateWarningsTable();

        // Functions to change the view/screen of the window
        void Homepage() override;
        void ViewStudents();
        void ViewStaff();
        void ViewModules();
        void ViewGroups();
        void ViewConflicts();

    private slots:
        void SwitchPage(int _incr);
        void EditModule();

    public:
        AdminHomeWindow();

};


#endif //TIMETABLINGAPP_ADMINHOMEWINDOW_H
