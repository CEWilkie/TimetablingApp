//
// Created by cew05 on 17/10/2024.
//

#include "AdminHomeWindow.h"

#include <utility>

Status::Status(const std::string &_l) {
    statusBase->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    statusName->setText(_l.c_str());

    // add to layout
    statusLayout->addWidget(statusName, 0, 0, 1, 2, Qt::AlignLeft);
    statusLayout->addWidget(actionLabel, 1, 0, 1, 1, Qt::AlignLeft);
    statusLayout->addWidget(actionIcon, 1, 1, 1, 1, Qt::AlignRight);

    statusName->setObjectName("ttSlotInfo");
    actionIcon->setObjectName("actionIcon");
    actionIcon->setFixedSize(15, 15);
}


StatusTable::StatusTable(const std::string& _label, std::function<StatusList()> _fsFunc) {
    label->setText(_label.c_str());
    fetchStatusFunction = std::move(_fsFunc);

    // set up table widget and layout
    tableBase->setObjectName("baseContainerWidget");
    tableBase->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Expanding);
    baseLayout->addWidget(label, 0, 0, 1, 1);
    baseLayout->addWidget(table, 1, 0, 1, 1);

    label->setObjectName("standardLabel");

    // set up table
    table->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Expanding);
    table->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionMode(QAbstractItemView::NoSelection);
    table->setHorizontalHeaderLabels({_label.c_str()});
    table->setColumnWidth(0, 200);
}

void StatusTable::PopulateTable() {
    // remove prior data
    for (int row = 0; row < statusList.size(); row++) {
        table->setCellWidget(row, 0, nullptr);
    }
    statusList.clear();

    // retrieve status data
    statusList = fetchStatusFunction();

    // apply to table
    for (int row = 0; row < statusList.size(); row++) {
        table->setCellWidget(row, 0, statusList[row]->GetBaseWidget());
    }
}





AdminHomeWindow::AdminHomeWindow() : BasicWindow() {
    // Central Widget setup
    centralWidget->addWidget(cwModulesPage);
    centralWidget->addWidget(cwGroupsPage);
    centralWidget->addWidget(cwConflictsPage);

    // Menubar setup
    auto switchToHome = new QAction("&Overview", userOptions);
    auto switchToModules = new QAction("&Edit Course Modules", userOptions);
    auto switchToGroups = new QAction("&Edit Student Groups", userOptions);
    auto switchToConflicts = new QAction("&Mangage Timetable Conflicts", userOptions);
    window->menuBar()->addActions({switchToHome, switchToModules, switchToGroups, switchToConflicts});

    // homepage setup
    homepageLayout->addWidget(welcomeLabel, 0, 0, 1, 3, Qt::AlignJustify);
    homepageLayout->addWidget(modulesTable->GetBaseWidget(), 1, 0, 1, 1);
    homepageLayout->addWidget(groupsTable->GetBaseWidget(), 1, 1, 1, 1);
    homepageLayout->addWidget(conflictsTable->GetBaseWidget(), 1, 2, 1, 1);

    // Modules setup
    modulesTable->PopulateTable();

    // Student groups Section


    // Group list


    // Timetable Unresolved Conflicts List


    // Timetable Conflicts list


    // Populate the overview lists
    PopulateStudentGroups();
    PopulateStudentModules();
    SearchForTimetableConflicts();

    // connect functions
    QObject::connect(switchToHome, &QAction::triggered, [this]{Homepage();});
    QObject::connect(switchToModules, &QAction::triggered, [this]{ViewModules();});
    QObject::connect(switchToGroups, &QAction::triggered, [this]{ViewGroups();});
    QObject::connect(switchToConflicts, &QAction::triggered, [this]{ViewConflicts();});



    // Module View



}

void AdminHomeWindow::Homepage() {
    // ensure all tables are returned to the homepage
    homepageLayout->addWidget(modulesTable->GetBaseWidget(), 1, 0, 1, 1);
    homepageLayout->addWidget(groupsTable->GetBaseWidget(), 1, 1, 1, 1);
    homepageLayout->addWidget(conflictsTable->GetBaseWidget(), 1, 2, 1, 1);
    centralWidget->setCurrentWidget(cwHomepage);
}

StatusList AdminHomeWindow::PopulateStudentModules() {
    StatusList sl {};

    auto modules = {"Software Engineering", "Systems Software"};

    for (auto& m : modules) {
        sl.push_back(std::make_unique<Status>(m));
    }

    return sl;
}

StatusList AdminHomeWindow::PopulateStudentGroups() {
    StatusList sl {};

    return sl;
}

StatusList AdminHomeWindow::SearchForTimetableConflicts() {
    StatusList sl {};

    return sl;
}

void AdminHomeWindow::ViewModules() {
    // move the module table view
    modulesPageLayout->addWidget(modulesTable->GetBaseWidget(), 0, 0, 1, 1);
    centralWidget->setCurrentWidget(cwModulesPage);
}

void AdminHomeWindow::ViewGroups() {
    groupsPageLayout->addWidget(groupsTable->GetBaseWidget(), 0, 0, 1, 1);
    centralWidget->setCurrentWidget(cwGroupsPage);
}

void AdminHomeWindow::ViewConflicts() {
    conflictsPageLayout->addWidget(conflictsTable->GetBaseWidget(), 0, 0, 1, 1);
    centralWidget->setCurrentWidget(cwConflictsPage);
}