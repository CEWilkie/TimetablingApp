//
// Created by cew05 on 04/12/2024.
//

#include "AdminHomeWindow.h"

using namespace SQLiteInterface;

AdminHomeWindow::AdminHomeWindow() : BasicWindow() {

/*
 * CENTRAL WIDGET PAGE SETUP
 */

    // Central Widget Setup
    centralWidget->addWidget(cwStudentsPage);
    centralWidget->addWidget(cwStaffPage);
    centralWidget->addWidget(cwModulesPage);
    centralWidget->addWidget(cwGroupsPage);
    centralWidget->addWidget(cwTimetablePage);

    // Menubar setup
    window->menuBar()->addAction("&System Overview", [this]{Homepage();});
    window->menuBar()->addAction("&Timetable View and Edit", [this]{ViewPage(page::timetable);});

    auto accountManageMenu = new QMenu("&Manage Accounts", userOptions);
    accountManageMenu->addAction("&Manage Student Accounts", [this]{ViewPage(page::student);});
    accountManageMenu->addAction("&Manage Staff Accounts", [this]{ViewPage(page::staff);});
    window->menuBar()->addMenu(accountManageMenu);

    auto manageCourseMenu = new QMenu("&Manage Course", userOptions);
    manageCourseMenu->addAction("&Manage Student Groups", [this]{ViewPage(page::group);});
    manageCourseMenu->addAction("&Manage Course Modules", [this]{ViewPage(page::module);});
    window->menuBar()->addMenu(manageCourseMenu);

/*
 * HOMEPAGE SETUP
 */

    // Homepage banner setup
    homepageLayout->addWidget(homepageHeader, 0,0,1,3);
    homepageHeader->setLabelPosition(0, 1, 1, 1);
    homepageHeader->addWidget(prevPage, 0, 0, 1, 1);
    homepageHeader->addWidget(nextPage, 0, 2, 1, 1);
    homepageHeader->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);

    // Perform homepage setup functions
    AdminHomeWindow::Homepage();

    // Connect Homepage Functions
    QObject::connect(prevPage, &QPushButton::clicked, [this]{ SwitchPage(-1);});
    QObject::connect(nextPage, &QPushButton::clicked, [this]{ SwitchPage(1);});

/*
 * STUDENT ACCOUNTS
 */

    // Student Accounts Page Setup
    cwStudentsPage->addWidget(spEditAccountBase, 0, 1, 1, 1);
    cwStudentsPage->addWidget(spCreateAccountBase, 0, 2, 1, 1);
    studentAccountsTable.PopulateTable();

    // Search
    auto* spAccountTableBase = studentAccountsTable.GetSecondaryBase();
    spAccountTableBase->addWidgets(spSearchID.GetWidgets(), 0, 0);
    spAccountTableBase->addWidgets(spSearchType.GetWidgets(), 1, 0);
    spAccountTableBase->addWidget(spSearchAccounts, 2, 0, 1, 2);
    studentAccountsTable.AssignStatusRemovalFunction(std::bind(&AdminHomeWindow::DeleteStudentAccount, this, std::placeholders::_1));

    // Edit Student Account
    spEditAccountBase->addWidget(spClearChanges, 1, 0, 1, 2);
    spEditAccountBase->addWidgets(spChangeName.GetWidgets(), 2, 0);
    spEditAccountBase->addWidgets(spChangeType.GetWidgets(), 3, 0);
    spEditAccountBase->addWidgets(spChangeGroup.GetWidgets(), 4, 0);
    spEditAccountBase->addWidget(spCommitChanges, 5, 0, 1, 2);
    spEditAccountBase->addWidget(spDeleteAccount, 7, 0, 1, 2);
    spDeleteAccount->hide();
    spCommitChanges->hide();

    // Create Student Account
    spCreateAccountBase->addWidgets(spCreateName.GetWidgets(), 1, 0);
    spCreateAccountBase->addWidgets(spCreateType.GetWidgets(), 2, 0);
    spCreateAccountBase->addWidgets(spCreateGroup.GetWidgets(), 3, 0);
    spCreateAccountBase->addWidget(spCreateAccount, 4, 0, 1, 2);

    // Function Connections
    QObject::connect(spSearchAccounts, &QPushButton::clicked, [this]{studentAccountsTable.PopulateTable();});
    QObject::connect(spSearchID.GetInputWidget(), &QLineEdit::returnPressed, [this]{studentAccountsTable.PopulateTable();});
    QObject::connect(spSearchType.GetInputWidget(), &QComboBox::currentTextChanged, [this]{studentAccountsTable.PopulateTable();});

    QObject::connect(spClearChanges, &QPushButton::clicked, [this]{ClearSelection();});
    QObject::connect(spCommitChanges, &QPushButton::clicked, [this]{ UpdateStudentAccount();});
    QObject::connect(spCreateAccount, &QPushButton::clicked, [this]{ CreateStudentAccount();});
    QObject::connect(spDeleteAccount, &QPushButton::clicked, [this]{ DeleteStudentAccount(nullptr);});
    QObject::connect(studentAccountsTable.GetTableWidget(), &QTableWidget::cellClicked, [this]{EditAccount();});

/*
 * STAFF ACCOUNTS
 */

/*
 * STUDENT GROUPS
 */

    // Groups Page Section Setup
    cwGroupsPage->addWidget(gpEditGroupBase, 0, 1, 1, 1);
    cwGroupsPage->addWidget(gpCreateGroupBase, 0, 2, 1, 1);
    groupsTable.PopulateTable();

    // Search Groups
    auto* gpGroupTableBase = groupsTable.GetSecondaryBase();
    gpGroupTableBase->addWidgets(gpSearchName.GetWidgets(), 0, 0);
    gpGroupTableBase->addWidgets(gpSearchModule.GetWidgets(), 1, 0);
    gpGroupTableBase->addWidget(gpSearchGroup, 2, 0, 1, 2);
    groupsTable.AssignStatusRemovalFunction(std::bind(&AdminHomeWindow::DeleteGroup, this, std::placeholders::_1));

    // Edit
    gpModulesList.GetTableWidget()->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Minimum);
    gpEditGroupBase->addWidget(gpClearChanges, 1, 0, 1, 3);
    gpEditGroupBase->addWidgets(gpChangeName.GetWidgets(), 2, 0);
    gpEditGroupBase->addWidget(gpModulesList.GetBaseWidget(), 3, 0, 1, 3);

    gpEditGroupBase->addWidgets(gpAddModuleSelect.GetWidgets(), 4, 0);
    gpEditGroupBase->addWidget(gpAddModule, 4, 2, 1, 1);
    gpEditGroupBase->addWidget(gpCommitChanges, 5, 0, 1, 3);
    gpEditGroupBase->addWidget(gpDeleteGroup, 6, 0, 1, 3);

    gpModulesList.AssignStatusRemovalFunction(std::bind(&AdminHomeWindow::RemoveGroupModule, this, std::placeholders::_1));
    gpCommitChanges->hide();
    gpDeleteGroup->hide();

    // Create
    gpCreateGroupBase->addWidgets(gpCreateName.GetWidgets(), 1, 0);
    gpCreateGroupBase->addWidget(gpCreateGroup, 2, 0, 1, 2);

    // Functionality
    QObject::connect(gpSearchGroup, &QPushButton::clicked, [this]{groupsTable.PopulateTable();});
    QObject::connect(gpSearchName.GetInputWidget(), &QLineEdit::returnPressed, [this]{groupsTable.PopulateTable();});
    QObject::connect(gpSearchModule.GetInputWidget(), &QComboBox::currentTextChanged, [this]{groupsTable.PopulateTable();});

    QObject::connect(gpClearChanges, &QPushButton::clicked, [this]{ClearGroupSelection();});
    QObject::connect(gpCommitChanges, &QPushButton::clicked, [this]{ UpdateGroup();});
    QObject::connect(gpCreateGroup, &QPushButton::clicked, [this]{ CreateGroup();});
    QObject::connect(gpDeleteGroup, &QPushButton::clicked, [this]{ DeleteGroup(nullptr);});
    QObject::connect(gpAddModule, &QPushButton::clicked, [this]{AddGroupModule();});
    QObject::connect(groupsTable.GetTableWidget(), &QTableWidget::cellClicked, [this]{EditGroup();});

/*
 * STUDENT MODULES
 */

    // Modules Page Section Setup
    cwModulesPage->addWidget(mpEditModuleBase, 0, 1, 1, 1);
    cwModulesPage->addWidget(mpCreateModuleBase, 0, 2, 1, 1);
    modulesTable.PopulateTable();

    // Search Modules
    auto* mpModuleTableBase = modulesTable.GetSecondaryBase();
    mpModuleTableBase->addWidgets(mpSearchName.GetWidgets(), 0, 0);
    mpModuleTableBase->addWidgets(mpSearchGroup.GetWidgets(), 1, 0);
    mpModuleTableBase->addWidget(mpSearchModules, 2, 0, 1, 2);
    modulesTable.AssignStatusRemovalFunction(std::bind(&AdminHomeWindow::DeleteModule, this, std::placeholders::_1));

    // Edit Module
    mpEditModuleBase->addWidget(mpClearChanges, 1, 0, 1, 2);
    mpEditModuleBase->addWidgets(mpChangeName.GetWidgets(), 2, 0);
    mpEditModuleBase->addWidgets(mpChangeLeader.GetWidgets(), 3, 0);
    mpEditModuleBase->addWidget(mpCommitChanges, 4, 0, 1, 2);
    mpEditModuleBase->addWidget(mpDeleteModule, 6, 0, 1, 2);
    mpDeleteModule->hide();
    mpCommitChanges->hide();

    // Create Module
    mpCreateModuleBase->addWidgets(mpCreateName.GetWidgets(), 1, 0);
    mpCreateModuleBase->addWidgets(mpCreateLeader.GetWidgets(), 2, 0);
    mpCreateModuleBase->addWidget(mpCreateModule, 4, 0, 1, 2);

    // Module Page functions
    QObject::connect(mpSearchModules, &QPushButton::clicked, [this]{modulesTable.PopulateTable();});
    QObject::connect(mpSearchName.GetInputWidget(), &QLineEdit::returnPressed, [this]{modulesTable.PopulateTable();});
    QObject::connect(mpSearchGroup.GetInputWidget(), &QComboBox::currentTextChanged, [this]{modulesTable.PopulateTable();});

    QObject::connect(mpClearChanges, &QPushButton::clicked, [this]{ClearModuleSelection();});
    QObject::connect(mpCommitChanges, &QPushButton::clicked, [this]{ UpdateModule();});
    QObject::connect(mpCreateModule, &QPushButton::clicked, [this]{ CreateModule();});
    QObject::connect(mpDeleteModule, &QPushButton::clicked, [this]{ DeleteModule(nullptr);});
    QObject::connect(modulesTable.GetTableWidget(), &QTableWidget::cellClicked, [this]{EditModule();});

/*
 * FULL TIMETABLE VIEW
 */

    // Timetable Page Section Setup
    cwTimetablePage->addWidget(ttpSearchLessonBase, 0, 0, 1, 2);
    cwTimetablePage->addWidget(ttpCreateLessonBase, 0, 2, 1, 1);
    cwTimetablePage->addWidget(ttpEditLessonBase, 0, 3, 1, 1);
    ttpEditLessonBase->hide();
    ttpCreateLessonBase->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);

    // Search
    ttpSearchLessonBase->addWidget(ttpTimetable.getBase(), 1, 0, 1, 4);
    ttpSearchLessonBase->addWidgets(ttpSearchGroup.GetWidgets(), 2, 0);
    ttpSearchLessonBase->addWidgets(ttpSearchModule.GetWidgets(), 2, 2);
    ttpSearchLessonBase->addWidgets(ttpSearchStudent.GetWidgets(), 3, 0);
    ttpSearchLessonBase->addWidgets(ttpSearchStaff.GetWidgets(), 3, 2);
    ttpSearchLessonBase->addWidgets(ttpSearchRoom.GetWidgets(), 4, 0);
    ttpSearchLessonBase->addWidgets(ttpSearchType.GetWidgets(), 4, 2);
    ttpTimetable.getBase()->addWidget(ttpSearch, 4, 0, 1, 1, Qt::AlignLeft);
    UpdateTimetable();

    // Create Lesson
    ttpCreateLessonBase->addWidgets(ttpCreateGroup.GetWidgets(), 1, 0);
    ttpCreateLessonBase->addWidgets(ttpCreateModule.GetWidgets(), 2, 0);
    ttpCreateLessonBase->addWidgets(ttpCreateRoom.GetWidgets(), 3, 0);
    ttpCreateLessonBase->addWidgets(ttpCreateType.GetWidgets(), 4, 0);
    ttpCreateLessonBase->addWidgets(ttpCreateDay.GetWidgets(), 5, 0);
    ttpCreateLessonBase->addWidgets(ttpCreateStartTime.GetWidgets(), 6, 0);
    ttpCreateLessonBase->addWidgets(ttpCreateDuration.GetWidgets(), 7, 0);
    ttpCreateLessonBase->addWidget(ttpCreateLesson, 8, 0, 1, 2);
    ttpCreateDay.GetInputWidget()->setVerticalHeaderFormat(QCalendarWidget::VerticalHeaderFormat::NoVerticalHeader);
    ttpCreateDay.GetInputWidget()->setHorizontalHeaderFormat(QCalendarWidget::HorizontalHeaderFormat::NoHorizontalHeader);
    ttpCreateDay.GetInputWidget()->setGridVisible(true);
    UpdateDropdowns();

    // Edit Lesson




    // Connect Functionality
    QObject::connect(ttpSearch, &QPushButton::clicked, [this]{UpdateTimetable();});
    QObject::connect(ttpCreateLesson, &QPushButton::clicked, [this]{CreateLesson();});
    QObject::connect(ttpTimetable.getTable(), &QTableWidget::cellClicked, [this]{EditLesson();});
}

/**
 * SWITCH USER VIEW
 */

void AdminHomeWindow::Homepage() {
    // ensure all tables are returned to the homepage
    studentAccountsTable.GetBaseWidget()->setParent(nullptr);
    staffAccountsTable.GetBaseWidget()->setParent(nullptr);
    groupsTable.GetBaseWidget()->setParent(nullptr);
    modulesTable.GetBaseWidget()->setParent(nullptr);
    warningsTable.GetBaseWidget()->setParent(nullptr);

    if (page == 0) {
        homepageLayout->addWidget(studentAccountsTable.GetBaseWidget(), 1, 0, 1, 1);
        homepageLayout->addWidget(staffAccountsTable.GetBaseWidget(), 1, 1, 1, 1);
    }

    else if (page == 1) {
        homepageLayout->addWidget(groupsTable.GetBaseWidget(), 1, 0, 1, 1);
        homepageLayout->addWidget(modulesTable.GetBaseWidget(), 1, 1, 1, 1);
        // lessons
    }

    else {
        homepageLayout->addWidget(warningsTable.GetBaseWidget(), 1, 0, 1, 1);
    }

    centralWidget->setCurrentWidget(cwHomepage);
}

/**
 * @brief
 * Switch the current page of the Admin Window Overview
 * @param
 * _incr increment of +-1 to page
 */

void AdminHomeWindow::SwitchPage(int _incr) {
    page += _incr;
    if (page > 2) page = 0;
    if (page < 0) page = 2;

    // Update Homepage
    Homepage();
}

void AdminHomeWindow::ViewPage(enum AdminHomeWindow::page _page) {
    switch (_page) {
        case page::student:
            cwStudentsPage->addWidget(studentAccountsTable.GetBaseWidget(), 0, 0, 1, 1);
            centralWidget->setCurrentWidget(cwStudentsPage);
            break;

        case page::staff:
            break;

        case page::group:
            cwGroupsPage->addWidget(groupsTable.GetBaseWidget(), 0, 0, 1, 1);
            centralWidget->setCurrentWidget(cwGroupsPage);
            break;

        case page::module:
            cwModulesPage->addWidget(modulesTable.GetBaseWidget(), 0, 0, 1, 1);
            centralWidget->setCurrentWidget(cwModulesPage);
            break;

        case page::timetable:
            centralWidget->setCurrentWidget(cwTimetablePage);
            SetupTimetablePage();
            break;

        case page::warnings:
//            cwTimetablePage->addWidget(warningsTable.GetBaseWidget(), 0, 0, 1, 1);
            break;
    }
}
