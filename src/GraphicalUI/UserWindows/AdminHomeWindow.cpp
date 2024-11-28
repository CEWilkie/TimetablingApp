//
// Created by cew05 on 17/10/2024.
//

#include "AdminHomeWindow.h"
#include "../../UserAccounts/AccountManager.h"

#include <QObject>

AdminHomeWindow::AdminHomeWindow() : BasicWindow() {
    // Central Widget setup
    centralWidget->addWidget(cwStudentsPage->get());
    centralWidget->addWidget(cwStaffPage->get());
    centralWidget->addWidget(cwModulesPage->get());
    centralWidget->addWidget(cwGroupsPage->get());
    centralWidget->addWidget(cwTimetablePage->get());

    // Menubar setup
    auto switchToOverview = new QAction("&Overview", userOptions);

    auto accountManageMenu = new QMenu("&Manage Accounts", userOptions);
    accountManageMenu->addAction("&Manage Student Accounts", [this]{ViewStudents();});
    accountManageMenu->addAction("&Manage Staff Accounts", [this]{ViewStaff();});

    auto manageCourseMenu = new QMenu("&Manage Course", userOptions);
    manageCourseMenu->addAction("&Manage Student Groups", [this]{ViewGroups();});
    manageCourseMenu->addAction("&Manage Course Modules", [this]{ViewModules();});

    auto switchToTimetable = new QAction("&Timetable View and Edit", userOptions);
    window->menuBar()->addActions({switchToOverview, switchToTimetable});
    window->menuBar()->addMenu(accountManageMenu);
    window->menuBar()->addMenu(manageCourseMenu);

    // homepage setup
    homepageLayout->addWidget(homepageHeader->get(), 0,0,1,3);
    homepageHeader->SetLabelPosition(0, 1, 1, 1);
    homepageHeader->addWidget(prevPage, 0, 0, 1, 1);
    homepageHeader->addWidget(nextPage, 0, 2, 1, 1);
    homepageHeader->get()->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);

    AdminHomeWindow::Homepage();


/*
 * STUDENT ACCOUNTS
 */

    // Student Accounts Page Setup
    cwStudentsPage->addWidget(spEditStudentBase->get(), 0, 1, 1, 1);
    cwStudentsPage->addWidget(spCreateStudentBase->get(), 0, 2, 1, 1);

    // Search
    auto* searchBase = studentAccountsTable.GetSecondaryBase();
    searchBase->addWidgets(spSearchStudentID.GetWidgets(), 0, 0);
    searchBase->addWidgets(spSearchStudentGroup.GetWidgets(), 1, 0);
    searchBase->addWidget(spSearchStudentsAccounts, 2, 0, 1, 2);

    // Edit Student Account
    spEditStudentBase->addWidgets(spChangeName.GetWidgets(), 1, 0);
    spEditStudentBase->addWidgets(spChangeType.GetWidgets(), 2, 0);
    spEditStudentBase->addWidgets(spChangeGroup.GetWidgets(), 3, 0);
    spEditStudentBase->addWidget(spCommitChanges, 4, 0, 1, 2);

    // Create Student Account
    spCreateStudentBase->addWidgets(spStudentName.GetWidgets(), 1, 0);
    spCreateStudentBase->addWidgets(spStudentType.GetWidgets(), 2, 0);
    spCreateStudentBase->addWidgets(spStudentGroup.GetWidgets(), 3, 0);
    spCreateStudentBase->addWidget(spCreateAccount, 4, 0, 1, 2);

    // Function Connections
    QObject::connect(spSearchStudentsAccounts, &QPushButton::clicked, [this]{studentAccountsTable.PopulateTable();});
    QObject::connect(spSearchStudentID.GetInputWidget(), &QLineEdit::returnPressed, [this]{studentAccountsTable.PopulateTable();});
    QObject::connect(spSearchStudentGroup.GetInputWidget(), &QComboBox::currentTextChanged, [this]{studentAccountsTable.PopulateTable();});
    QObject::connect(spCommitChanges, &QPushButton::clicked, [this]{UpdateAccount();});
    QObject::connect(spCreateAccount, &QPushButton::clicked, [this]{CreateAccount();});

/*
 * STAFF ACCOUNTS
 */



/*
 * STUDENT MODULES
 */


    // Modules View Edit Module Layout
    cwModulesPage->addWidget(emBase->get(), 0, 1, 1, 1);
    emBase->addWidget(emAddGroupLabel, 1, 0, 1, 1, Qt::AlignLeft);
    emBase->addWidget(emGroupSelect, 1, 1, 1, 1, Qt::AlignJustify);
    emBase->addWidget(emAddGroup, 1, 2, 1, 1);
    emBase->addWidget(emCurrentModuleLead, 3, 0, 1, 3, Qt::AlignLeft);
    emBase->addWidget(emModuleLead, 4, 0, 1, 1, Qt::AlignLeft);
    emBase->addWidget(emModuleLeaderOptions, 4, 1, 1, 1, Qt::AlignJustify);
    emBase->addWidget(emSetModuleLead, 4, 2, 1, 1);
    emBase->addWidget(packingWidget, 10, 1, 1, 1);
    packingWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);






    // Populate Tables
    studentAccountsTable.PopulateTable();
    staffAccountsTable.PopulateTable();
    modulesTable.PopulateTable();
    groupsTable.PopulateTable();
    warningsTable.PopulateTable();

    // Menubar Functions
    QObject::connect(switchToOverview, &QAction::triggered, [this]{Homepage();});
    QObject::connect(switchToTimetable, &QAction::triggered, [this]{ViewConflicts();});

    // Overview Page Functions
    QObject::connect(prevPage, &QPushButton::clicked, [this]{ SwitchPage(-1);});
    QObject::connect(nextPage, &QPushButton::clicked, [this]{ SwitchPage(1);});

    // Account Edit / Creation Functions
    QObject::connect(spSearchStudentsAccounts, &QPushButton::clicked, [this]{studentAccountsTable.PopulateTable();});
    QObject::connect(spCreateAccount, &QPushButton::clicked, [this]{CreateAccount();});

    // Module Page functions
    QObject::connect(modulesTable.GetTableWidget(), &QTableWidget::cellClicked, [this]{EditModule();});
}



/*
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


void AdminHomeWindow::ViewStudents() {
    cwStudentsPage->addWidget(studentAccountsTable.GetBaseWidget(), 0, 0, 1, 1);
    centralWidget->setCurrentWidget(cwStudentsPage->get());
}


void AdminHomeWindow::ViewStaff() {

}


void AdminHomeWindow::ViewModules() {
    // move the module table view
    cwModulesPage->addWidget(modulesTable.GetBaseWidget(), 0, 0, 1, 1);
    centralWidget->setCurrentWidget(cwModulesPage->get());
}



void AdminHomeWindow::ViewGroups() {
    cwGroupsPage->addWidget(groupsTable.GetBaseWidget(), 0, 0, 1, 1);
    centralWidget->setCurrentWidget(cwGroupsPage->get());
}



void AdminHomeWindow::ViewConflicts() {
    cwTimetablePage->addWidget(warningsTable.GetBaseWidget(), 0, 0, 1, 1);
    centralWidget->setCurrentWidget(cwTimetablePage->get());
}



/*
 * POPULATE STATUS TABLES
 */


StatusList<Student> AdminHomeWindow::PopulateStudentList() {
    StatusList<Student> sl;

    SQLite users;
    if (users.OpenDatabase(db::users, SQLITE_OPEN_READONLY) != SQLITE_OK) {
        printf("FAILED TO OPEN DB::USERS: %s\n", users.GetLatestError().second.c_str());
        return sl;
    }

    if (users.AttachDatabase(db::timetable, "ttbl") != SQLITE_OK) {
        printf("FAILED TO ATTACH DB::TIMETABLE: %s\n", users.GetLatestError().second.c_str());
        return sl;
    }

    // Retrieve search terms
    std::string idSearchString = spSearchStudentID.Text();
    std::string studentType = spSearchStudentGroup.GetInputWidget()->currentText().toStdString();
    std::string idString;

    std::string query = "select Student.type, Student.id, Student.name, Student.groupID from Student";

    if (!studentType.empty()) {
        std::string queryAppend = " where Student.type = '" + studentType + "'";
        query += queryAppend;
    }

    if (!idString.empty()){
        std::string queryAppend = " and Student.id like '" + idString + "' || '%'";
        query += queryAppend;
    }

    if (users.ExecuteUnchecked(query) != SQLITE_OK) {
        printf("FAILED TO RETRIEVE STUDENT DATA: %s\n", users.GetLatestError().second.c_str());
        return sl;
    }

    int max = 100;
    for (const Record& record : users.GetRecords()) {
        // impose limit on records
        max--;
        if (max <= 0) break;

        std::string studentID = record.columnData[0] + record.columnData[1];
        if (studentID.length() == 1) studentID += "-1";

        Group* group {nullptr}; //TODO: use groupID to find group

        auto student = new Student(studentID, record.columnData[1]);
        student->SetGroup(group);

        sl.push_back(std::make_unique<Status<Student>>(student, studentID));
    }

    return sl;
}

StatusList<Staff> AdminHomeWindow::PopulateStaffList() {
    StatusList<Staff> staffList;

    return staffList;
}

StatusList<Module> AdminHomeWindow::PopulateStudentModules() {
    StatusList<Module> sl {};

    std::vector<Module*> modules;
    modules.push_back(new Module());
    modules.back()->moduleLeader = "Teachy McTeachface";
    modules.back()->moduleName = "Python Programming";
    modules.push_back(new Module());

    for (auto& m : modules) {
        sl.push_back(std::make_unique<Status<Module>>(m, m->moduleName));
    }

    return sl;
}

StatusList<Group> AdminHomeWindow::PopulateStudentGroups() {
    StatusList<Group> sl {};

    return sl;
}

StatusList<int> AdminHomeWindow::PopulateWarningsTable() {
    StatusList<int> sl {};

    return sl;
}








/*
 * PRIVATE SLOTS
 */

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



void AdminHomeWindow::EditModule() {
    if (centralWidget->currentWidget() != cwModulesPage->get()) return;

    // fetch row index clicked to find status clicked
    auto status = modulesTable.GetSelectedStatus();
    if (status == nullptr) {
        emGroupSelect->clear();
        emGroupSelect->setPlaceholderText("No Module Selected");
        emModuleLead->setText("Current Module Leader: No Module Selected");
        emModuleLeaderOptions->clear();
        emModuleLeaderOptions->setPlaceholderText("No Module Selected");
        return;
    }

    // set up module page
    Module* module = static_cast<Module*>(status->GetObject());
    if (module == nullptr) return;

    emModuleLead->setText("Current Module Leader: " + (QString)module->moduleLeader.c_str());

}


void AdminHomeWindow::CreateAccount() {
    std::string nameInput = spStudentName.Text();
    std::string userTypeInput = spStudentType.GetInputWidget()->currentText().toStdString();
    std::string userGroupInput = spStudentGroup.GetInputWidget()->currentText().toStdString();

    if (nameInput.empty()) {
        printf("YOU REALLY NEED A BETTER WARNING THAN A PRINT STATEMENT\n"
               "anyway, bad name mate. its empty.\n");
        return;
    }

    std::string userType {(char)toupper(userTypeInput[0])};
    if (userType != "N" && userType != "T") {
        printf("YOU REALLY NEED A BETTER WARNING THAN A PRINT STATEMENT\n"
               "anyway, bad usertype mate. its not n / t.\n");
        return;
    }

    // Checks passed, add account into db

    // TODO: WARNING EXECUTING UNCHECKED

    SQLite users;
    if (users.OpenDatabase(db::users, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB USERS: %s\n", users.GetLatestError().second.c_str());
        return;
    }

    std::string defaultPassword = EncryptString("password1");

    std::string createStudent = "insert into Student (type, name, password) values ("
                                "'" + userType + "', '" + nameInput + "','" + defaultPassword + "')";

    if (users.ExecuteUnchecked(createStudent) != SQLITE_OK) {
        printf("FAILED TO CREATE STUDENT: %s\n", users.GetLatestError().second.c_str());
    }

    studentAccountsTable.PopulateTable();
}


void AdminHomeWindow::EditAccount() {

}



void AdminHomeWindow::UpdateAccount() {
    std::string nameInput = spChangeName.Text();
    std::string userTypeInput = spChangeType.GetInputWidget()->currentText().toStdString();
    std::string userGroupInput = spStudentGroup.GetInputWidget()->currentText().toStdString();

    if (nameInput.empty()) {
        printf("YOU REALLY NEED A BETTER WARNING THAN A PRINT STATEMENT\n"
               "anyway, bad name mate. its empty.\n");
        return;
    }

    std::string userType {(char)toupper(userTypeInput[0])};
    if (userType != "N" && userType != "T") {
        printf("YOU REALLY NEED A BETTER WARNING THAN A PRINT STATEMENT\n"
               "anyway, bad usertype mate. its not n / t.\n");
        return;
    }

    // Checks passed, add account into db

    // TODO: WARNING EXECUTING UNCHECKED

    SQLite users;
    if (users.OpenDatabase(db::users, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB USERS: %s\n", users.GetLatestError().second.c_str());
        return;
    }

    std::string defaultPassword = EncryptString("password1");

    std::string createStudent = "insert into Student (type, name, password) values ("
                                "'" + userType + "', '" + nameInput + "','" + defaultPassword + "')";

    if (users.ExecuteUnchecked(createStudent) != SQLITE_OK) {
        printf("FAILED TO CREATE STUDENT: %s\n", users.GetLatestError().second.c_str());
    }

    studentAccountsTable.PopulateTable();
}