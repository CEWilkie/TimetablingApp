//
// Created by cew05 on 17/10/2024.
//

#include "AdminHomeWindow.h"

using namespace SQLiteInterface;

AdminHomeWindow::AdminHomeWindow() : BasicWindow() {

/*
 * CENTRAL WIDGET PAGE SETUP
 */

    // Central Widget Setup
    centralWidget->addWidget(cwStudentsPage->get());
    centralWidget->addWidget(cwStaffPage->get());
    centralWidget->addWidget(cwModulesPage->get());
    centralWidget->addWidget(cwGroupsPage->get());
    centralWidget->addWidget(cwTimetablePage->get());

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
    homepageLayout->addWidget(homepageHeader->get(), 0,0,1,3);
    homepageHeader->setLabelPosition(0, 1, 1, 1);
    homepageHeader->addWidget(prevPage, 0, 0, 1, 1);
    homepageHeader->addWidget(nextPage, 0, 2, 1, 1);
    homepageHeader->get()->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);

    // Perform homepage setup functions
    AdminHomeWindow::Homepage();

    // Connect Homepage Functions
    QObject::connect(prevPage, &QPushButton::clicked, [this]{ SwitchPage(-1);});
    QObject::connect(nextPage, &QPushButton::clicked, [this]{ SwitchPage(1);});

/*
 * STUDENT ACCOUNTS
 */

    // Student Accounts Page Setup
    cwStudentsPage->addWidget(spEditAccountBase->get(), 0, 1, 1, 1);
    cwStudentsPage->addWidget(spCreateAccountBase->get(), 0, 2, 1, 1);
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
    cwGroupsPage->addWidget(gpEditGroupBase->get(), 0, 1, 1, 1);
    cwGroupsPage->addWidget(gpCreateGroupBase->get(), 0, 2, 1, 1);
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
    cwModulesPage->addWidget(mpEditModuleBase->get(), 0, 1, 1, 1);
    cwModulesPage->addWidget(mpCreateModuleBase->get(), 0, 2, 1, 1);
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
    cwTimetablePage->addWidget(ttpSearchLessonBase->get(), 0, 0, 1, 2);
    cwTimetablePage->addWidget(ttpCreateLessonBase->get(), 0, 2, 1, 1);
    ttpCreateLessonBase->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);

    // Search
    ttpSearchLessonBase->addWidget(ttpTimetable.GetBaseWidget(), 1, 0, 1, 4);
    ttpSearchLessonBase->addWidgets(ttpSearchGroup.GetWidgets(), 2, 0);
    ttpSearchLessonBase->addWidgets(ttpSearchModule.GetWidgets(), 2, 2);
    ttpSearchLessonBase->addWidgets(ttpSearchStudent.GetWidgets(), 3, 0);
    ttpSearchLessonBase->addWidgets(ttpSearchStaff.GetWidgets(), 3, 2);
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

    // Connect Functionality
    QObject::connect(ttpSearchGroup.GetInputWidget(), &QComboBox::currentTextChanged, [this]{UpdateTimetable();});
    QObject::connect(ttpCreateLesson, &QPushButton::clicked, [this]{CreateLesson();});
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
            centralWidget->setCurrentWidget(cwStudentsPage->get());
            break;

        case page::staff:
            break;

        case page::group:
            cwGroupsPage->addWidget(groupsTable.GetBaseWidget(), 0, 0, 1, 1);
            centralWidget->setCurrentWidget(cwGroupsPage->get());
            break;

        case page::module:
            cwModulesPage->addWidget(modulesTable.GetBaseWidget(), 0, 0, 1, 1);
            centralWidget->setCurrentWidget(cwModulesPage->get());
            break;

        case page::timetable:
            centralWidget->setCurrentWidget(cwTimetablePage->get());
            break;

        case page::warnings:
//            cwTimetablePage->addWidget(warningsTable.GetBaseWidget(), 0, 0, 1, 1);
            break;
    }
}

/**
 * STUDENT PAGE FUNCTIONALITY
 */

StatusList<ModifiableRecord> AdminHomeWindow::PopulateStudentList() {

    // Retrieve search values
    std::string idSearchString = spSearchID.Text();
    std::string studentType = spSearchType.GetInputWidget()->currentText().toStdString();

    // Query Student Table for records
    Table::fieldNames fetch {"type", "id", "name", "groupID"};
    Table::fields search {{"id", Types::like}, {"type", Types::exact}};
    Table::values use {idSearchString, studentType};

    ModifiableRecords records = STUDENT.FetchModifiable(fetch, search, use);

    // Create Statuses from Students
    StatusList<ModifiableRecord> recordList {};
    for (const auto& record : records) {
        std::string label = std::string(record["type"]) + record["id"] + " | " + record["name"];
        recordList.push_back(std::make_unique<Status<ModifiableRecord>>(record, label));
    }

    return recordList;
}

void AdminHomeWindow::CreateStudentAccount() {

    // Retrieve new Student values from inputs
    std::string nameInput = spCreateName.Text();
    std::string userTypeInput = spCreateType.GetInputWidget()->currentText().toStdString();
    std::string userGroupInput = spCreateGroup.GetInputWidget()->currentText().toStdString();

    // Input validation
    if (nameInput.empty()) {
        spCreateName.GetInputWidget()->setPlaceholderText("Student Name is required!");
        return;
    }

    // Checks passed, create new Student Account into db with default password

    Table::fieldNames fields {"type", "name", "password"};
    Table::values values {{(char)toupper(userTypeInput[0])}, nameInput, EncryptString("password1")};

    if (STUDENT.Create(fields, values)) {
        studentAccountsTable.PopulateTable();
    }

    ClearSelection();
}


void AdminHomeWindow::EditAccount() {
    editingStudent = *studentAccountsTable.GetSelectedStatus()->GetObject();

    // Populate Edit Widgets with data from Student
    spChangeName.GetInputWidget()->setText(editingStudent["name"]);
    spChangeType.GetInputWidget()->setCurrentText(editingStudent["type"]);

    // Retrieve all groups
    Table::fieldNames fetch {"id", "groupName"};
    Records groupRecords = GROUPS.Fetch(fetch, {}, {});
    Record studentGroup;

    std::vector<std::string> groupNames {};
    for (const auto& group : groupRecords) {
        groupNames.emplace_back(group["groupName"]);

        // store copy if the user belongs to this group
        if (editingStudent.Get("groupID") == group.Get("id"))
            studentGroup = group;
    }

    // add groups into student group selection list
    spChangeGroup.GetInputWidget()->clear();
    spChangeGroup.GetInputWidget()->addItems(groupRecords, groupNames);

    if (studentGroup.GetValues().empty())
        spChangeGroup.GetInputWidget()->setCurrentIndex(-1);
    else
        spChangeGroup.GetInputWidget()->setCurrentObject(studentGroup);

    spCommitChanges->show();
    spDeleteAccount->show();
}


void AdminHomeWindow::ClearSelection() {
    editingStudent = ModifiableRecord();

    spChangeName.GetInputWidget()->setText("");
    spChangeGroup.GetInputWidget()->setCurrentIndex(-1);
    spChangeGroup.GetInputWidget()->clear();

    spCommitChanges->hide();
    spDeleteAccount->hide();
}


void AdminHomeWindow::UpdateStudentAccount() {
    if (editingStudent == ModifiableRecord()) return;

    // Retrieve inputs for new data
    std::string nameInput = spChangeName.Text();
    std::string userTypeInput = spChangeType.GetInputWidget()->currentText().toStdString();
    Record* group = spChangeGroup.GetInputWidget()->getCurrentObject();

    // Input Validation
    if (nameInput.empty()) {
        spChangeName.GetInputWidget()->setPlaceholderText("Student Name is required!");
        return;
    }

    std::string newGroupID = (group != nullptr) ? (*group)["id"] : "-1";

    // Update Student with new data
    editingStudent.Set("type", userTypeInput);
    editingStudent.Set("name", nameInput);
    editingStudent.Set("groupID", newGroupID);

    if (editingStudent.PushUpdate()) {
        studentAccountsTable.PopulateTable();
        editingStudent = ModifiableRecord();
    }

    ClearSelection();
}

void AdminHomeWindow::DeleteStudentAccount(void* _studentAccount) {
    if (_studentAccount != nullptr) {
        // priority goes to caller, not current selection
        editingStudent = *(ModifiableRecord*)_studentAccount;
    }
    else if (editingStudent == ModifiableRecord())
        return;

    std::string warning = "Are you sure you want to delete user account <" + std::string(editingStudent["name"]) + ">?";

    // popup confirmation
    QMessageBox::StandardButton response;
    response = QMessageBox::question(spEditAccountBase->get(), "Careful!",
                                     warning.c_str());

    if (response != QMessageBox::Yes) return;

    // confirmation recieved, delete student account
    editingStudent.MarkToDelete();
    if (editingStudent.PushUpdate()) {
        studentAccountsTable.PopulateTable();
        editingStudent = ModifiableRecord();
    }

    ClearSelection();
}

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
    Table::values use {"(select moduleID from ModuleGroups where groupID = " + std::string(editingGroup["id"]) + ")"};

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
    Table::values values {std::string((*module)["name"]) + "_" + std::string(editingGroup["groupName"]),
                          std::string(editingGroup["id"]), std::string((*module)["id"])};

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
    Table::values use {std::string((*moduleRecord)["id"]), std::string(editingGroup["id"])};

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

    std::string warning = "Are you sure you want to delete Group <" + std::string(editingGroup["groupName"]) + ">?";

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

/**
 * MODULE PAGE FUNCTIONALITY
 */

StatusList<ModifiableRecord> AdminHomeWindow::PopulateStudentModules() {
    // Retrieve inputs
    std::string searchName = mpSearchName.Text();

    // Input validation
    // ...

    // Query Student Table for records
    Table::fieldNames fetch {"id", "name", "moduleLeaderID"};
    ModifiableRecords records = MODULES.FetchModifiable(fetch, {}, {});

    StatusList<ModifiableRecord> slRecords {};
    for (const ModifiableRecord& record : records) {
        slRecords.push_back(std::make_unique<Status<ModifiableRecord>>(record, record["name"]));
    }

    return slRecords;
}


void AdminHomeWindow::CreateModule() {

    // Retrieve inputs
    std::string moduleName = mpCreateName.Text();
    Staff* moduleLeader {nullptr};

    // Input Validation
    if (moduleName.empty()) {
        mpCreateName.GetInputWidget()->setPlaceholderText("Module Name is required!");
        return;
    }

    // Create new Module
    Table::fieldNames fields {"name"};
    Table::values values {moduleName};

    if (MODULES.Create(fields, values)) {
        modulesTable.PopulateTable();
    }
}

void AdminHomeWindow::EditModule() {
    editingModule = *modulesTable.GetSelectedStatus()->GetObject();

    mpChangeName.GetInputWidget()->setText(editingModule["name"]);
    mpCommitChanges->show();
    mpDeleteModule->show();
}

void AdminHomeWindow::ClearModuleSelection() {
    editingModule = ModifiableRecord();

    mpChangeName.GetInputWidget()->setText("");
    mpChangeLeader.GetInputWidget()->setText("");

    mpCommitChanges->hide();
    mpDeleteModule->hide();
}

void AdminHomeWindow::UpdateModule() {
    if (editingModule == ModifiableRecord()) return;

    // retrieve inputs
    std::string newName = mpChangeName.Text();
    std::string newLeaderStr = mpChangeLeader.Text();

    // Validate inputs
    if (newName.empty()) {
        mpChangeName.GetInputWidget()->setPlaceholderText("Module Name is required!");
        return;
    }

    // TODO: get moduleLeader for module update
    Staff* newLeader {};

    Table::fieldNames fields {"name"};
    Table::values values {newName};

    editingModule.Set("name", newName);
    if (editingModule.PushUpdate()) {
        modulesTable.PopulateTable();
        editingModule = ModifiableRecord();
    }

    ClearModuleSelection();
}

void AdminHomeWindow::DeleteModule(void* _module) {
    if (_module != nullptr) {
        // Caller takes priority
        editingModule = *(ModifiableRecord*)_module;
    }
    else if (editingModule == ModifiableRecord())
        return;

    std::string warning = "Are you sure you want to delete module <" + std::string(editingModule["name"]) + ">?";

    // popup confirmation
    QMessageBox::StandardButton response;
    response = QMessageBox::question(mpEditModuleBase->get(), "Careful!",
                                     warning.c_str());

    if (response != QMessageBox::Yes) return;

    editingModule.MarkToDelete();
    if (editingModule.PushUpdate()) {
        modulesTable.PopulateTable();
        editingModule = ModifiableRecord();
    }

    ClearSelection();
}




/*
 * POPULATE STATUS TABLES
 */




StatusList<ModifiableRecord> AdminHomeWindow::PopulateStaffList() {
    StatusList<ModifiableRecord> staffList;

    return staffList;
}


StatusList<int> AdminHomeWindow::PopulateWarningsTable() {
    StatusList<int> sl {};

    return sl;
}


void AdminHomeWindow::UpdateTimetable() {

    // Retrieve Inputs
    Record* group = ttpSearchGroup.GetInputWidget()->getCurrentObject();
    Record* module = ttpSearchModule.GetInputWidget()->getCurrentObject();
    Student* student {};
    Staff* staff {};

    std::string studentID = ttpSearchStudent.Text();
    std::string staffStr = ttpSearchStaff.Text();

    // Query Lessons Table for records
    Table::fieldNames fetch {"id", "moduleGroupID", "room", "type", "startTime", "duration"};
    Table::fields search {};
    Table::values use {};

    Records lessonRecords = LESSONS.Fetch(fetch, {}, {});

    Lesson::list lessons;
    for (const Record& lesson : lessonRecords) {
        // Retrieve Module from moduleGroup
        fetch = {"id", "name", "moduleLeaderID"};
        search = {{"id", Types::in}};
        use = {"(select moduleID from ModuleGroups where id = " + std::string(lesson["moduleGroupID"]) + ")"};

        Records moduleRecords = MODULES.Fetch(fetch, search, use);
        if (moduleRecords.empty()) continue;
        Module m(std::stoi(moduleRecords[0]["id"]), moduleRecords[0]["name"], nullptr);

        // Retrieve Group from moduleGroup
        fetch = {"id", "groupName"};
        search = {{"id", Types::in}};
        use = {"(select groupID from ModuleGroups where id = " + std::string(lesson["moduleGroupID"]) + ")"};

        Records groupRecords = GROUPS.Fetch(fetch, search, use);
        if (groupRecords.empty()) continue;
        Group g(std::stoi(groupRecords[0]["id"]), groupRecords[0]["groupName"]);

        // parse time, duration from start and duration strings
        tm startTime {}, endTime {};
        std::istringstream dateTimeStream(lesson["startTime"]);
        dateTimeStream >> std::get_time(&startTime, "%d-%m-%Y %H:%M");

        dateTimeStream = std::istringstream(lesson["duration"]);
        dateTimeStream >> std::get_time(&endTime, "%H:%M");
        Lesson::duration d = {int(endTime.tm_hour), int(endTime.tm_min)};

        lessons.emplace_back(m, g, lesson["room"], lesson["Type"],
                             lesson["startTime"], d);
    }

    ttpTimetable.SetLessons(lessons);
    ttpTimetable.DisplayLessons();
}


void AdminHomeWindow::CreateLesson() {

    // Retrieve inputs
    Record* group = ttpCreateGroup.GetInputWidget()->getCurrentObject();
    Record* module = ttpCreateModule.GetInputWidget()->getCurrentObject();
    std::string room = ttpCreateRoom.Text();
    std::string type = ttpCreateType.Text();
    QDate date = ttpCreateDay.GetInputWidget()->selectedDate();
    QTime time = ttpCreateStartTime.GetInputWidget()->time();
    QTime duration = ttpCreateDuration.GetInputWidget()->time();

    if (group == nullptr) {
        ttpCreateGroup.GetInputWidget()->setPlaceholderText("A Group is Required!");
        return;
    }

    if (module == nullptr) {
        ttpCreateModule.GetInputWidget()->setPlaceholderText("A Module is Required!");
        return;
    }

    // Fetch modulegroup
    Table::fieldNames fetch {"id"};
    Table::fields search {{"moduleID", Types::exact}, {"groupID", Types::exact}};
    Table::values use {std::string((*module)["id"]), std::string((*group)["id"])};

    Records moduleRecords = MODULEGROUPS.Fetch(fetch, search, use);

    // Ensure modulegroup exists
    if (moduleRecords.empty()) {
        printf("group does not have that module");
        return;
    }

    // Parse datetime, duration from inputs
    QDateTime startTime(date, time);
    std::string startTimeStr = startTime.toString("dd-MM-yyyy hh:mm").toStdString();
    std::string durationStr = duration.toString("hh:mm").toStdString();

    // Create Lesson
    Table::fieldNames fields {"moduleGroupID", "type", "room", "startTime", "duration"};
    Table::values values {moduleRecords[0]["id"], type, room, startTimeStr, durationStr};

    if (LESSONS.Create(fields, values)) {
        UpdateTimetable();
    }
}


void AdminHomeWindow::UpdateDropdowns() {

    // Query Groups Table for records
    Table::fieldNames fetch {"id", "groupName"};
    Records groupRecords = GROUPS.Fetch(fetch, {}, {});

    std::vector<std::string> groupNames {};
    for (const Record& group : groupRecords) {
        groupNames.emplace_back(group["groupName"]);
    }
    ttpCreateGroup.GetInputWidget()->addItems(groupRecords, groupNames);

    // Query Modules table for records
    fetch = {"id", "name", "moduleLeaderID"};
    Records moduleRecords = MODULES.Fetch(fetch, {}, {});

    std::vector<std::string> moduleNames {};
    for (const Record& module : moduleRecords) {
        moduleNames.emplace_back(module["name"]);
    }
    ttpCreateModule.GetInputWidget()->addItems(moduleRecords, moduleNames);
}