//
// Created by cew05 on 17/10/2024.
//

#ifndef TIMETABLINGAPP_ADMINHOMEWINDOW_H
#define TIMETABLINGAPP_ADMINHOMEWINDOW_H

#include <functional>

#include "BasicWindow.h"

#include "../ComplexWidgets/StatusTable.h"
#include "../ComplexWidgets/PromptedInput.h"
#include "../ComplexWidgets/ComboBoxComplex.h"
#include "../ComplexWidgets/Timetable.h"
#include "../ComplexWidgets/PopupWindow.h"

#include "../../Timetabling/Module.h"
#include "../../Timetabling/Group.h"
#include "../../UserAccounts/Student.h"
#include "../../UserAccounts/Staff.h"

#include <QMessageBox>
#include <QCalendarWidget>
#include <QTimeEdit>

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

/**
 * @brief
 * Contains GUI Widgets for user interaction and required functions for widgets.
 *
 * <br> Widget Naming Scheme:
 * <br><br> prefix 'cw' indicates that a widget is a "centralWidget" meaning that it is directly set into the
 * windowStack's centralWidget QWidgetStack as a child. These widgets are the root of all "screens" within a window.
 *
 * <br><br> the remaining prefixes indicate to which page a widget belongs to:
 *
 * <br> 'sp' = "StudentPage"
 * <br> 'stp' = "StaffPage"
 * <br> 'gp' = "GroupPage"
 * <br> 'mp' = "ModulePage"
 * <br> 'ttp' = "TimetablePage"
 */

class AdminHomeWindow : public BasicWindow {
    private:
        // Tables
        StatusTable<Staff> staffAccountsTable = StatusTable<Staff>("Staff Accounts", [this] { return PopulateStaffList(); });
        StatusTable<int> warningsTable = StatusTable<int>("System Warnings", [this] { return PopulateWarningsTable(); });

    /*
     * SYSTEM OVERVIEW / HOMEPAGE
     */

        // Homepage
        int page = 0;
        BaseWidget* homepageHeader = new BaseWidget(style::BASELABELLED, "System Overview");
        QPushButton* prevPage = new QPushButton("<", homepageHeader->get());
        QPushButton* nextPage = new QPushButton(">", homepageHeader->get());

        // View Swapping
        enum class page {
                student, staff, group, module, timetable, warnings,
        };

        void Homepage() override;
        void SwitchPage(int _incr);
        void ViewPage(enum page _page);

    /*
     * STUDENT ACCOUNTS
     */

        // Student Accounts Page
        BaseWidget* cwStudentsPage = new BaseWidget();
        BaseWidget* spEditAccountBase = new BaseWidget(style::BASELABELLED, "Edit Student Account");
        BaseWidget* spCreateAccountBase = new BaseWidget(style::BASELABELLED, "Create New Student Account");

        // Search
        StatusTable<Student> studentAccountsTable = StatusTable<Student>("Student Accounts", [this] { return PopulateStudentList(); });
        PromptedInput<QLineEdit> spSearchID = PromptedInput<QLineEdit>("Search By ID:");
        PromptedInput<QComboBox> spSearchType = PromptedInput<QComboBox>("Search By Type:", {"N", "T"});
        PromptedObjectMenu<Group> spSearchGroup = PromptedObjectMenu<Group>("Search By Group:");
        QPushButton* spSearchAccounts = new QPushButton("Search");

        // Edit Account
        QPushButton* spClearChanges = new QPushButton("Clear Changes", spEditAccountBase->get());
        PromptedInput<QLineEdit> spChangeName = PromptedInput<QLineEdit>("Change Student Name:");
        PromptedInput<QComboBox> spChangeType = PromptedInput<QComboBox>("Change Student Type:", {"N", "T"});
        PromptedObjectMenu<Group> spChangeGroup = PromptedObjectMenu<Group>("Assigned Group:");
        QPushButton* spCommitChanges = new QPushButton("Update Account", spEditAccountBase->get());
        QPushButton* spDeleteAccount = new QPushButton("Delete Student Account", spEditAccountBase->get());
        Student* editingStudent {};

        // Create Account
        PromptedInput<QLineEdit> spCreateName = PromptedInput<QLineEdit>("Student Name:");
        PromptedInput<QComboBox> spCreateType = PromptedInput<QComboBox>("Student Type:", {"N", "T"});
        PromptedInput<QComboBox> spCreateGroup = PromptedInput<QComboBox>("Student Group:");
        QPushButton* spCreateAccount = new QPushButton("Create Account", spCreateAccountBase->get());

        // Functions
        StatusList<Student> PopulateStudentList();
        void CreateStudentAccount();
        void EditAccount();
        void ClearSelection();
        void UpdateStudentAccount();
        void DeleteStudentAccount(void* _studentAccount);

    /*
     * STAFF ACCOUNTS
     */

        // Staff Accounts Page
        BaseWidget* cwStaffPage = new BaseWidget();

        // Staff Functions
        StatusList<Staff> PopulateStaffList();

    /*
     * STUDENT GROUPS
     */

        // Student Groups Page
        BaseWidget* cwGroupsPage = new BaseWidget();
        BaseWidget* gpEditGroupBase = new BaseWidget(style::BASELABELLED, "Edit Student Group");
        BaseWidget* gpCreateGroupBase = new BaseWidget(style::BASELABELLED, "Create New Student Group");

        // Search
        StatusTable<Group> groupsTable = StatusTable<Group>("Student Groups", [this] { return PopulateStudentGroups(); });
        PromptedInput<QLineEdit> gpSearchName = PromptedInput<QLineEdit>("Search By Name:");
        PromptedInput<QComboBox> gpSearchModule = PromptedInput<QComboBox>("Search By Module:");
        QPushButton* gpSearchGroup = new QPushButton("Search");

        // Edit
        QPushButton* gpClearChanges = new QPushButton("Clear Changes", gpEditGroupBase->get());
        PromptedInput<QLineEdit> gpChangeName = PromptedInput<QLineEdit>("Change Group Name:");
        StatusTable<Module> gpModulesList = StatusTable<Module>("Group Modules", [this]{ return FetchGroupModules(); }, style::NONE);
        PromptedObjectMenu<Module> gpAddModuleSelect = PromptedObjectMenu<Module>("Add Module To Group:");
        QPushButton* gpAddModule = new QPushButton("+", gpEditGroupBase->get());
        QPushButton* gpCommitChanges = new QPushButton("Update Group", gpEditGroupBase->get());
        QPushButton* gpDeleteGroup = new QPushButton("Delete Group", gpEditGroupBase->get());
        Group* editingGroup {};

        // Create
        PromptedInput<QLineEdit> gpCreateName = PromptedInput<QLineEdit>("Group Name:");
        QPushButton* gpCreateGroup = new QPushButton("Create Group", gpCreateGroupBase->get());

        // Student Functions
        StatusList<Group> PopulateStudentGroups();
        StatusList<Module> FetchGroupModules();
        void AddGroupModule();
        void RemoveGroupModule(void* _module);
        void CreateGroup();
        void EditGroup();
        void ClearGroupSelection();
        void UpdateGroup();
        void DeleteGroup(void* _group);

    /*
     * STUDENT MODULES
     */

        // Student Modules Page
        BaseWidget* cwModulesPage = new BaseWidget();
        BaseWidget* mpEditModuleBase = new BaseWidget(style::BASELABELLED, "Edit Student Module");
        BaseWidget* mpCreateModuleBase = new BaseWidget(style::BASELABELLED, "Create New Student Module");

        // Search
        StatusTable<Module> modulesTable = StatusTable<Module>("Student Modules", [this] { return PopulateStudentModules(); });
        PromptedInput<QLineEdit> mpSearchName = PromptedInput<QLineEdit>("Search By Name:");
        PromptedInput<QComboBox> mpSearchGroup = PromptedInput<QComboBox>("Search By Group:");
        QPushButton* mpSearchModules = new QPushButton("Search");

        // Edit Module
        QPushButton* mpClearChanges = new QPushButton("Clear Changes", mpEditModuleBase->get());
        PromptedInput<QLineEdit> mpChangeName = PromptedInput<QLineEdit>("Change Module Name:");
        PromptedInput<QLineEdit> mpChangeLeader = PromptedInput<QLineEdit>("Change Module Leader:");
        QPushButton* mpCommitChanges = new QPushButton("Update Module", mpEditModuleBase->get());
        QPushButton* mpDeleteModule = new QPushButton("Delete Module", mpEditModuleBase->get());
        Module* editingModule {};

        // Create Module
        PromptedInput<QLineEdit> mpCreateName = PromptedInput<QLineEdit>("Module Name:");
        PromptedInput<QLineEdit> mpCreateLeader = PromptedInput<QLineEdit>("Module Leader:");
        QPushButton* mpCreateModule = new QPushButton("Create Module", mpCreateModuleBase->get());

        // Functions
        StatusList<Module> PopulateStudentModules();
        void CreateModule();
        void EditModule();
        void ClearModuleSelection();
        void UpdateModule();
        void DeleteModule(void* _module);

    /*
     * FULL TIMETABLE VIEW + SEARCH
     */

        // Timetable View + Edit Page
        BaseWidget* cwTimetablePage = new BaseWidget();
        BaseWidget* ttpSearchLessonBase = new BaseWidget(style::BASELABELLED, "Full Timetable Search");
        BaseWidget* ttpCreateLessonBase = new BaseWidget(style::BASELABELLED, "Create Lesson");
        BaseWidget* ttpEditLessonBase = new BaseWidget(style::BASELABELLED, "Edit Lesson");

        // Timetable Search
        Timetable ttpTimetable = Timetable(ttpSearchLessonBase->get());
        PromptedObjectMenu<Group> ttpSearchGroup = PromptedObjectMenu<Group>("Search By Group:");
        PromptedObjectMenu<Module> ttpSearchModule = PromptedObjectMenu<Module>("Search By Module:");
        PromptedInput<QLineEdit> ttpSearchStudent = PromptedInput<QLineEdit>("Search By StudentID:");
        PromptedInput<QLineEdit> ttpSearchStaff = PromptedInput<QLineEdit>("Search By Staff:");

        // Create Lesson
        PromptedObjectMenu<Group> ttpCreateGroup = PromptedObjectMenu<Group>("For Group:");
        PromptedObjectMenu<Module> ttpCreateModule = PromptedObjectMenu<Module>("For Module:");
        PromptedInput<QLineEdit> ttpCreateRoom = PromptedInput<QLineEdit>("Lesson Room:");
        PromptedInput<QLineEdit> ttpCreateType = PromptedInput<QLineEdit>("Lesson Type:");
        PromptedInput<QCalendarWidget> ttpCreateDay = PromptedInput<QCalendarWidget>("Select Day:");
        PromptedInput<QTimeEdit> ttpCreateStartTime = PromptedInput<QTimeEdit>("Start Time:");
        PromptedInput<QTimeEdit> ttpCreateDuration = PromptedInput<QTimeEdit>("Duration:");
        QPushButton* ttpCreateLesson = new QPushButton("Create Lesson", ttpCreateLessonBase->get());
        // Edit Lesson


        // Functions
        void UpdateTimetable();
        void CreateLesson();
        void UpdateDropdowns();

    /*
     * INTERNAL PRIVATE FUNCTIONS
     */
        StatusList<int> PopulateWarningsTable();


    public:
        AdminHomeWindow();

};


#endif //TIMETABLINGAPP_ADMINHOMEWINDOW_H
