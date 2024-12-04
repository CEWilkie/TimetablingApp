//
// Created by cew05 on 17/10/2024.
//

#ifndef TIMETABLINGAPP_ADMINHOMEWINDOW_H
#define TIMETABLINGAPP_ADMINHOMEWINDOW_H

#include <functional>

#include <QMessageBox>
#include <QCalendarWidget>
#include <QTimeEdit>

#include "../BasicWindow.h"

#include "../../ComplexWidgets/StatusTable.h"
#include "../../ComplexWidgets/PromptedInput.h"
#include "../../ComplexWidgets/ComboBoxComplex.h"
#include "../../ComplexWidgets/Timetable.h"
#include "../../ComplexWidgets/PopupWindow.h"

// TODO: Define and manage types of sessions (e.g., lectures, labs).
// TODO: Register lecturers and assign them to modules and sessions.
// TODO: Add, edit, and delete rooms (lecture halls, labs, etc.).
// TODO: Seperate Year Timetables
// TODO: Search for timetable conflicts (Advanced Feature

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
        // typedef Widgets
        typedef StatusTable<SQLiteInterface::Record> StaticRecordTable;
        typedef StatusTable<SQLiteInterface::ModifiableRecord> RecordTable;
        typedef PromptedInput<ComboBoxObjects<SQLiteInterface::Record>> PromptedSelect;

        // Tables
        RecordTable staffAccountsTable = RecordTable("Staff Accounts", [this] { return PopulateStaffList(); });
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
        RecordTable studentAccountsTable = RecordTable("Student Accounts", [this] { return PopulateStudentList(); });
        PromptedInput<QLineEdit> spSearchID = PromptedInput<QLineEdit>("Search By ID:");
        PromptedInput<QComboBox> spSearchType = PromptedInput<QComboBox>("Search By Type:", {"N", "T"});
        PromptedSelect spSearchGroup = PromptedSelect("Search By Group:");
        QPushButton* spSearchAccounts = new QPushButton("Search");

        // Edit Account
        QPushButton* spClearChanges = new QPushButton("Clear Changes", spEditAccountBase->get());
        PromptedInput<QLineEdit> spChangeName = PromptedInput<QLineEdit>("Change Student Name:");
        PromptedInput<QComboBox> spChangeType = PromptedInput<QComboBox>("Change Student Type:", {"N", "T"});
        PromptedSelect spChangeGroup = PromptedSelect("Assigned Group:");
        QPushButton* spCommitChanges = new QPushButton("Update Account", spEditAccountBase->get());
        QPushButton* spDeleteAccount = new QPushButton("Delete Student Account", spEditAccountBase->get());
        SQLiteInterface::ModifiableRecord editingStudent {};

        // Create Account
        PromptedInput<QLineEdit> spCreateName = PromptedInput<QLineEdit>("Student Name:");
        PromptedInput<QComboBox> spCreateType = PromptedInput<QComboBox>("Student Type:", {"N", "T"});
        PromptedInput<QComboBox> spCreateGroup = PromptedInput<QComboBox>("Student Group:");
        QPushButton* spCreateAccount = new QPushButton("Create Account", spCreateAccountBase->get());

        // Functions
        StatusList<SQLiteInterface::ModifiableRecord> PopulateStudentList();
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
        StatusList<SQLiteInterface::ModifiableRecord> PopulateStaffList();

    /*
     * STUDENT GROUPS
     */

        // Student Groups Page
        BaseWidget* cwGroupsPage = new BaseWidget();
        BaseWidget* gpEditGroupBase = new BaseWidget(style::BASELABELLED, "Edit Student Group");
        BaseWidget* gpCreateGroupBase = new BaseWidget(style::BASELABELLED, "Create New Student Group");

        // Search
        RecordTable groupsTable = RecordTable("Student Groups", [this] { return PopulateStudentGroups(); });
        PromptedInput<QLineEdit> gpSearchName = PromptedInput<QLineEdit>("Search By Name:");
        PromptedInput<QComboBox> gpSearchModule = PromptedInput<QComboBox>("Search By Module:");
        QPushButton* gpSearchGroup = new QPushButton("Search");

        // Edit
        QPushButton* gpClearChanges = new QPushButton("Clear Changes", gpEditGroupBase->get());
        PromptedInput<QLineEdit> gpChangeName = PromptedInput<QLineEdit>("Change Group Name:");
        StaticRecordTable gpModulesList = StaticRecordTable("Group Modules", [this]{ return FetchGroupModules(); }, style::NONE);
        PromptedSelect gpAddModuleSelect = PromptedSelect("Add Module To Group:");
        QPushButton* gpAddModule = new QPushButton("+", gpEditGroupBase->get());
        QPushButton* gpCommitChanges = new QPushButton("Update Group", gpEditGroupBase->get());
        QPushButton* gpDeleteGroup = new QPushButton("Delete Group", gpEditGroupBase->get());
        SQLiteInterface::ModifiableRecord editingGroup {};

        // Create
        PromptedInput<QLineEdit> gpCreateName = PromptedInput<QLineEdit>("Group Name:");
        QPushButton* gpCreateGroup = new QPushButton("Create Group", gpCreateGroupBase->get());

        // Student Functions
        StatusList<SQLiteInterface::ModifiableRecord> PopulateStudentGroups();
        StatusList<SQLiteInterface::Record> FetchGroupModules();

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
        RecordTable modulesTable = RecordTable("Student Modules", [this] { return PopulateStudentModules(); });
        PromptedInput<QLineEdit> mpSearchName = PromptedInput<QLineEdit>("Search By Name:");
        PromptedInput<QComboBox> mpSearchGroup = PromptedInput<QComboBox>("Search By Group:");
        QPushButton* mpSearchModules = new QPushButton("Search");

        // Edit Module
        QPushButton* mpClearChanges = new QPushButton("Clear Changes", mpEditModuleBase->get());
        PromptedInput<QLineEdit> mpChangeName = PromptedInput<QLineEdit>("Change Module Name:");
        PromptedInput<QLineEdit> mpChangeLeader = PromptedInput<QLineEdit>("Change Module Leader:");
        QPushButton* mpCommitChanges = new QPushButton("Update Module", mpEditModuleBase->get());
        QPushButton* mpDeleteModule = new QPushButton("Delete Module", mpEditModuleBase->get());
        SQLiteInterface::ModifiableRecord editingModule {};

        // Create Module
        PromptedInput<QLineEdit> mpCreateName = PromptedInput<QLineEdit>("Module Name:");
        PromptedInput<QLineEdit> mpCreateLeader = PromptedInput<QLineEdit>("Module Leader:");
        QPushButton* mpCreateModule = new QPushButton("Create Module", mpCreateModuleBase->get());

        // Functions
        StatusList<SQLiteInterface::ModifiableRecord> PopulateStudentModules();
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
        PromptedSelect ttpSearchGroup = PromptedSelect("Search By Group:");
        PromptedSelect ttpSearchModule = PromptedSelect("Search By Module:");
        PromptedInput<QLineEdit> ttpSearchStudent = PromptedInput<QLineEdit>("Search By StudentID:");
        PromptedInput<QLineEdit> ttpSearchStaff = PromptedInput<QLineEdit>("Search By Staff:");
        PromptedInput<QLineEdit> ttpSearchRoom = PromptedInput<QLineEdit>("Search By Room:");
        PromptedInput<QComboBox> ttpSearchType = PromptedInput<QComboBox>("Search By Type:", {"Lab", "Seminar", "Lecture", "Meeting"});
        QPushButton* ttpSearch = new QPushButton("Search Timetable");

        // Create Lesson
        PromptedSelect ttpCreateGroup = PromptedSelect("For Group:");
        PromptedSelect ttpCreateModule = PromptedSelect("For Module:");
        PromptedInput<QLineEdit> ttpCreateRoom = PromptedInput<QLineEdit>("Lesson Room:");
        PromptedInput<QComboBox> ttpCreateType = PromptedInput<QComboBox>("Lesson Type:", {"Lab", "Seminar", "Lecture", "Meeting"});
        PromptedInput<QCalendarWidget> ttpCreateDay = PromptedInput<QCalendarWidget>("Select Day:");
        PromptedInput<QTimeEdit> ttpCreateStartTime = PromptedInput<QTimeEdit>("Start Time:");
        PromptedInput<QTimeEdit> ttpCreateDuration = PromptedInput<QTimeEdit>("Duration:");
        QPushButton* ttpCreateLesson = new QPushButton("Create Lesson", ttpCreateLessonBase->get());

        // Edit Lesson
        QPushButton* ttpClearChanges = new QPushButton("Clear Changes", ttpEditLessonBase->get());
        QPushButton* ttpCommitChanges = new QPushButton("Push Changes", mpEditModuleBase->get());
        PromptedInput<QLineEdit> ttpEditRoom = PromptedInput<QLineEdit>("Lesson Room:");
        PromptedInput<QCalendarWidget> ttpEditDay = PromptedInput<QCalendarWidget>("Select Day:");
        PromptedInput<QTimeEdit> ttpEditStartTime = PromptedInput<QTimeEdit>("Start Time:");
        PromptedInput<QTimeEdit> ttpEditDuration = PromptedInput<QTimeEdit>("Duration:");
        SQLiteInterface::Lesson* editingLesson {};
        SQLiteInterface::Lesson editingLessonOriginal = SQLiteInterface::Lesson();

        // Functions
        void SetupTimetablePage();
        void UpdateDropdowns();

        void UpdateTimetable();
        void CreateLesson();
        void EditLesson();
        void UpdateLesson();
        void DeleteLesson();

    /*
     * INTERNAL PRIVATE FUNCTIONS
     */

        StatusList<int> PopulateWarningsTable();


    public:
        AdminHomeWindow();

};


#endif //TIMETABLINGAPP_ADMINHOMEWINDOW_H
