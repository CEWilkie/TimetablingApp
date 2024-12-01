//
// Created by cew05 on 17/10/2024.
//

#include "AdminHomeWindow.h"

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
    gpModulesList.GetSecondaryBase()->get()->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Minimum);
    gpModulesList.GetTableWidget()->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Minimum);
    gpEditGroupBase->addWidget(gpClearChanges, 1, 0, 1, 3);
    gpEditGroupBase->addWidgets(gpChangeName.GetWidgets(), 2, 0);
    gpEditGroupBase->addWidget(gpModulesList.GetBaseWidget(), 3, 0, 1, 3);
    gpEditGroupBase->addWidgets(gpAddModuleSelect.GetWidgets(), 4, 0);
    gpEditGroupBase->addWidget(gpAddModule, 4, 2, 1, 1);
    gpEditGroupBase->addWidget(gpCommitChanges, 5, 0, 1, 3);
    gpEditGroupBase->addWidget(gpDeleteGroup, 6, 0, 1, 3);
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

StatusList<Student> AdminHomeWindow::PopulateStudentList() {
    StatusList<Student> sl;

    // Retrieve search terms
    std::string idSearchString = spSearchID.Text();
    std::string studentType = spSearchType.GetInputWidget()->currentText().toStdString();

    Student::list students = Student::FetchAccounts(idSearchString, studentType, -1);

    for (const auto& student : students) {
        sl.push_back(std::make_unique<Status<Student>>(student, student.GetAccountName()));
    }

    return sl;
}

void AdminHomeWindow::CreateStudentAccount() {
    std::string nameInput = spCreateName.Text();
    std::string userTypeInput = spCreateType.GetInputWidget()->currentText().toStdString();
    std::string userGroupInput = spCreateGroup.GetInputWidget()->currentText().toStdString();

    if (nameInput.empty()) {
        spCreateName.GetInputWidget()->setPlaceholderText("Student Name is required!");
        return;
    }

    // Checks passed, create new Student Account into db
    if (Student::CreateAccount((char) toupper(userTypeInput[0]), nameInput, "password1")) {
        studentAccountsTable.PopulateTable();
    }
}


void AdminHomeWindow::EditAccount() {
    editingStudent = studentAccountsTable.GetSelectedStatus()->GetObject();

    // Populate Edit Widgets with data from Student
    spChangeName.GetInputWidget()->setText(editingStudent->GetUserFullName().c_str());
    spChangeType.GetInputWidget()->setCurrentText({editingStudent->GetType()});

    Group::list groups = Group::FetchGroups("");

    std::vector<std::string> groupNames {};
    for (const auto& group : groups) {
        groupNames.push_back(group.GetName());
    }

    spChangeGroup.GetInputWidget()->clear();
    spChangeGroup.GetInputWidget()->addItems(groups, groupNames);
    if (editingStudent->GetGroup() != nullptr)
        spChangeGroup.GetInputWidget()->setCurrentObject(*editingStudent->GetGroup());
    else
        spChangeGroup.GetInputWidget()->setCurrentIndex(-1);

    spCommitChanges->show();
    spDeleteAccount->show();
}


void AdminHomeWindow::ClearSelection() {
    editingStudent = nullptr;

    spChangeName.GetInputWidget()->setText("");
    spChangeGroup.GetInputWidget()->setCurrentIndex(-1);
    spChangeGroup.GetInputWidget()->clear();

    spCommitChanges->hide();
    spDeleteAccount->hide();
}


void AdminHomeWindow::UpdateStudentAccount() {
    if (editingStudent == nullptr) return;

    std::string nameInput = spChangeName.Text();
    std::string userTypeInput = spChangeType.GetInputWidget()->currentText().toStdString();
    Group* group = spChangeGroup.GetInputWidget()->getCurrentObject();

    if (nameInput.empty()) {
        spChangeName.GetInputWidget()->setPlaceholderText("Student Name is required!");
        return;
    }

    // Checks passed, add account into db
    if (Student::UpdateAccount(editingStudent->GetId(), (char)toupper(userTypeInput[0]),
                               nameInput, group->GetID())) {
        studentAccountsTable.PopulateTable();
    }

    ClearSelection();
}

void AdminHomeWindow::DeleteStudentAccount(void* _studentAccount) {
    printf("called");
    if (_studentAccount != nullptr)
        editingStudent = (Student*)_studentAccount;
    else if (editingStudent == nullptr)
        return;


    std::string warning = "Are you sure you want to delete user account <" + editingStudent->GetAccountName() + ">?";

    // popup confirmation
    QMessageBox::StandardButton response;
    response = QMessageBox::question(spEditAccountBase->get(), "Careful!",
                                     warning.c_str());

    if (response != QMessageBox::Yes) return;

    // confirmation recieved, delete student account
    if (Student::DeleteAccount(editingStudent->GetId())) {
        studentAccountsTable.PopulateTable();
    }

    ClearSelection();
}

/**
 * GROUP PAGE FUNCTIONALITY
 */

StatusList<Group> AdminHomeWindow::PopulateStudentGroups() {
    StatusList<Group> sl {};

    std::string searchName = gpSearchName.Text();

    auto groups = Group::FetchGroups(searchName);

    for (const auto& group : groups) {
        sl.push_back(std::make_unique<Status<Group>>(group, group.GetName()));
    }

    return sl;
}

StatusList<Module> AdminHomeWindow::FetchGroupModules() {
    StatusList<Module> sl {};

    auto modules = Module::FetchModules("", nullptr, editingGroup);

    for (const auto& module : modules) {
        sl.push_back(std::make_unique<Status<Module>>(module, module.GetName()));
    }

    return sl;
}

void AdminHomeWindow::AddGroupModule() {
    if (editingGroup == nullptr) return;

    Module* module = gpAddModuleSelect.GetInputWidget()->getCurrentObject();

    if (Group::UpdateGroupModules(*editingGroup, *module, true)) {
        gpModulesList.PopulateTable();
    }
}

void AdminHomeWindow::RemoveGroupModule() {
    if (editingGroup == nullptr) return;

    Module* module;

    if (Group::UpdateGroupModules(*editingGroup, *module, false)) {
        gpModulesList.PopulateTable();
    }
}

void AdminHomeWindow::CreateGroup() {
    std::string groupName = gpCreateName.Text();

    if (groupName.empty()) {
        gpCreateName.GetInputWidget()->setPlaceholderText("Group Name is Required!");
        return;
    }

    if (Group::CreateGroup(groupName)) {
        groupsTable.PopulateTable();
    }
}

void AdminHomeWindow::EditGroup() {
    editingGroup = groupsTable.GetSelectedStatus()->GetObject();

    gpChangeName.GetInputWidget()->setText(editingGroup->GetName().c_str());
    gpModulesList.PopulateTable();

    Module::list modules = Module::FetchModules("", nullptr, nullptr);
    std::vector<std::string> moduleNames {};
    for (const auto& module : modules) {
        moduleNames.push_back(module.GetName());
    }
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

    std::string newName = gpChangeName.Text();
    if (newName.empty()) {
        gpChangeName.GetInputWidget()->setPlaceholderText("Group Name is Required!");
        return;
    }

    if (Group::UpdateGroup(editingGroup->GetID(), newName)) {
        groupsTable.PopulateTable();
    }

    ClearSelection();
}

void AdminHomeWindow::DeleteGroup(void* _group) {
    if (_group != nullptr)
        editingGroup = (Group*)_group;
    else if (editingGroup == nullptr)
        return;

    std::string warning = "Are you sure you want to delete Group <" + editingGroup->GetName() + ">?";

    // popup confirmation
    QMessageBox::StandardButton response;
    response = QMessageBox::question(spEditAccountBase->get(), "Careful!",
                                     warning.c_str());

    if (response != QMessageBox::Yes) return;

    if (Group::DeleteGroup(editingGroup->GetID())) {
        groupsTable.PopulateTable();
    }

    ClearSelection();
}

/**
 * MODULE PAGE FUNCTIONALITY
 */

StatusList<Module> AdminHomeWindow::PopulateStudentModules() {
    StatusList<Module> sl {};

    std::string searchName = mpSearchName.Text();

    auto modules = Module::FetchModules(searchName, nullptr, nullptr);

    for (const auto& module : modules) {
        sl.push_back(std::make_unique<Status<Module>>(module, module.GetName()));
    }

    return sl;
}


void AdminHomeWindow::CreateModule() {
    std::string moduleName = mpCreateName.Text();
    Staff* moduleLeader {nullptr};

    if (moduleName.empty()) {
        mpCreateName.GetInputWidget()->setPlaceholderText("Module Name is required!");
        return;
    }

    if (Module::CreateModule(moduleName, moduleLeader)) {
        modulesTable.PopulateTable();
    }
}

void AdminHomeWindow::EditModule() {
    editingModule = modulesTable.GetSelectedStatus()->GetObject();

    mpChangeName.GetInputWidget()->setText(editingModule->GetName().c_str());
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

    std::string newName = mpChangeName.Text();
    std::string newLeaderStr = mpChangeLeader.Text();

    if (newName.empty()) {
        mpChangeName.GetInputWidget()->setPlaceholderText("Module Name is required!");
        return;
    }

    // TODO: get moduleLeader for module update
    Staff* newLeader {};

    if (Module::UpdateModule(editingModule->GetID(), newName, newLeader)) {
        modulesTable.PopulateTable();
    }

    ClearModuleSelection();
}

void AdminHomeWindow::DeleteModule(void* _module) {
    if (_module != nullptr)
        editingModule = (Module*)_module;
    else if (editingModule == nullptr)
        return;

    std::string warning = "Are you sure you want to delete module <" + editingModule->GetName() + ">?";

    // popup confirmation
    QMessageBox::StandardButton response;
    response = QMessageBox::question(mpEditModuleBase->get(), "Careful!",
                                     warning.c_str());

    if (response != QMessageBox::Yes) return;

    if (Module::DeleteModule(editingModule->GetID())) {
        modulesTable.PopulateTable();
    }

    ClearSelection();
}




/*
 * POPULATE STATUS TABLES
 */




StatusList<Staff> AdminHomeWindow::PopulateStaffList() {
    StatusList<Staff> staffList;

    return staffList;
}


StatusList<int> AdminHomeWindow::PopulateWarningsTable() {
    StatusList<int> sl {};

    return sl;
}


void AdminHomeWindow::UpdateTimetable() {
    Group* group = ttpSearchGroup.GetInputWidget()->getCurrentObject();
    Module* module = ttpSearchModule.GetInputWidget()->getCurrentObject();
    Student* student {};
    Staff* staff {};

    std::string studentID = ttpSearchStudent.Text();
    Student::list students = Student::FetchAccounts(studentID, "%", 0);
    if (!students.empty()) student = &students[0];

    auto staffStr = ttpSearchStaff.Text();

    Lesson::list lessons = Lesson::FetchLessons(group, module, student, staff);
    ttpTimetable.SetLessons(lessons);
    ttpTimetable.DisplayLessons();
}


void AdminHomeWindow::CreateLesson() {
    Group* group = ttpCreateGroup.GetInputWidget()->getCurrentObject();
    Module* module = ttpCreateModule.GetInputWidget()->getCurrentObject();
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

    // Ensure group has module
    Module::list modules = Module::FetchModules("", nullptr, group);
    if (!std::any_of(modules.begin(), modules.end(), [&](const Module& groupModule){
        return groupModule.GetID() == module->GetID();
    })) {
        printf("group does not have that module");
        return;
    }

    QDateTime startTime = QDateTime(date, time);
    std::string startDateTime = startTime.toString("dd-MM-yyyy hh:mm").toStdString();
    Lesson::duration d {duration.hour(), duration.minute()};

    Lesson lesson = Lesson(*module, *group, room, type, startDateTime, d);
    if (Lesson::CreateLesson(lesson)) {
        UpdateTimetable();
    }
}


void AdminHomeWindow::UpdateDropdowns() {
    Group::list groups = Group::FetchGroups("", -1);
    std::vector<std::string> groupNames;
    for (const auto& group : groups) {
        groupNames.push_back(group.GetName());
    }
    ttpCreateGroup.GetInputWidget()->addItems(groups, groupNames);

    Module::list modules = Module::FetchModules("", nullptr, nullptr);
    std::vector<std::string> moduleNames;
    for (const auto& module : modules) {
        moduleNames.push_back(module.GetName());
    }
    ttpCreateModule.GetInputWidget()->addItems(modules, moduleNames);
}