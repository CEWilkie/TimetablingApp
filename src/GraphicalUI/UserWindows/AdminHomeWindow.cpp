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
    cwStudentsPage->addWidget(spEditAccountBase->get(), 0, 1, 1, 1);
    cwStudentsPage->addWidget(spCreateAccountBase->get(), 0, 2, 1, 1);

    // Search
    auto* spAccountTableBase = studentAccountsTable.GetSecondaryBase();
    spAccountTableBase->addWidgets(spSearchID.GetWidgets(), 0, 0);
    spAccountTableBase->addWidgets(spSearchGroup.GetWidgets(), 1, 0);
    spAccountTableBase->addWidget(spSearchAccounts, 2, 0, 1, 2);

    // Edit Student Account
    spEditAccountBase->addWidget(spClearChanges, 1, 0, 1, 2);
    spEditAccountBase->addWidgets(spChangeName.GetWidgets(), 2, 0);
    spEditAccountBase->addWidgets(spChangeType.GetWidgets(), 3, 0);
    spEditAccountBase->addWidgets(spChangeGroup.GetWidgets(), 4, 0);
    spEditAccountBase->addWidget(spCommitChanges, 5, 0, 1, 2);
    spCommitChanges->hide();

    // Create Student Account
    spCreateAccountBase->addWidgets(spCreateName.GetWidgets(), 1, 0);
    spCreateAccountBase->addWidgets(spCreateType.GetWidgets(), 2, 0);
    spCreateAccountBase->addWidgets(spCreateGroup.GetWidgets(), 3, 0);
    spCreateAccountBase->addWidget(spCreateAccount, 4, 0, 1, 2);

    // Function Connections
    QObject::connect(spSearchAccounts, &QPushButton::clicked, [this]{studentAccountsTable.PopulateTable();});
    QObject::connect(spSearchID.GetInputWidget(), &QLineEdit::returnPressed, [this]{studentAccountsTable.PopulateTable();});
    QObject::connect(spSearchGroup.GetInputWidget(), &QComboBox::currentTextChanged, [this]{studentAccountsTable.PopulateTable();});

    QObject::connect(spClearChanges, &QPushButton::clicked, [this]{ClearSelection();});
    QObject::connect(spCommitChanges, &QPushButton::clicked, [this]{UpdateAccount();});
    QObject::connect(spCreateAccount, &QPushButton::clicked, [this]{CreateAccount();});
    QObject::connect(studentAccountsTable.GetTableWidget(), &QTableWidget::cellClicked, [this]{EditAccount();});

/*
 * STAFF ACCOUNTS
 */



/*
 * STUDENT MODULES
 */

    // Modules Page Section Setup
    cwModulesPage->addWidget(mpEditModuleBase->get(), 0, 1, 1, 1);
    cwModulesPage->addWidget(mpCreateModuleBase->get(), 0, 2, 1, 1);

    // Search Modules
    auto* mpModuleTableBase = modulesTable.GetSecondaryBase();
    mpModuleTableBase->addWidgets(mpSearchID.GetWidgets(), 0, 0);
    mpModuleTableBase->addWidgets(mpSearchGroup.GetWidgets(), 1, 0);
    mpModuleTableBase->addWidget(mpSearchModules, 2, 0, 1, 2);

    // Edit Student Account
    mpEditModuleBase->addWidget(mpClearChanges, 1, 0, 1, 2);
    mpEditModuleBase->addWidgets(mpChangeName.GetWidgets(), 2, 0);
    mpEditModuleBase->addWidgets(mpChangeLeader.GetWidgets(), 3, 0);
    mpEditModuleBase->addWidget(mpCommitChanges, 4, 0, 1, 2);
    mpCommitChanges->hide();

    // Create Student Account
    mpCreateModuleBase->addWidgets(mpCreateName.GetWidgets(), 1, 0);
    mpCreateModuleBase->addWidgets(mpCreateLeader.GetWidgets(), 2, 0);
    mpCreateModuleBase->addWidget(mpCreateModule, 4, 0, 1, 2);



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
    QObject::connect(spSearchAccounts, &QPushButton::clicked, [this]{studentAccountsTable.PopulateTable();});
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
    std::string idSearchString = spSearchID.Text();
    std::string studentType = spSearchGroup.GetInputWidget()->currentText().toStdString();
    std::string idString;

    std::string query = "select Student.type, Student.id, Student.name, Student.groupID from Student"
                        " where Student.type = '" + studentType + "'";

    if (!idSearchString.empty()){
        query += " and Student.id like '" + idSearchString + "' || '%'";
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

        auto student = new Student(record.columnData[0][0], std::stoi(record.columnData[1]), record.columnData[2]);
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

}


void AdminHomeWindow::CreateAccount() {
    std::string nameInput = spCreateName.Text();
    std::string userTypeInput = spCreateType.GetInputWidget()->currentText().toStdString();
    std::string userGroupInput = spCreateGroup.GetInputWidget()->currentText().toStdString();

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
    editingStudent = studentAccountsTable.GetSelectedStatus()->GetObject();

    // Populate Edit Widgets with data from Student
    spChangeName.GetInputWidget()->setText(editingStudent->GetUserFullName().c_str());
    spChangeType.GetInputWidget()->setCurrentText({editingStudent->GetType()});

    spCommitChanges->show();
}


void AdminHomeWindow::ClearSelection() {
    spChangeName.GetInputWidget()->setText("");
    spCommitChanges->hide();
}


void AdminHomeWindow::UpdateAccount() {
    if (editingStudent == nullptr) return;

    std::string nameInput = spChangeName.Text();
    std::string userTypeInput = spChangeType.GetInputWidget()->currentText().toStdString();
    std::string userGroupInput = spCreateGroup.GetInputWidget()->currentText().toStdString();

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

    std::string createStudent = "update Student set name = '" + nameInput + "', type = '" + userType + "' where "
                                "id = " + std::to_string(editingStudent->GetId());

    if (users.ExecuteUnchecked(createStudent) != SQLITE_OK) {
        printf("FAILED TO CREATE STUDENT: %s\n", users.GetLatestError().second.c_str());
        return;
    }

    studentAccountsTable.PopulateTable();
    ClearSelection();
}