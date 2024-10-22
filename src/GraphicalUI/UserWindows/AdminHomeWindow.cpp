//
// Created by cew05 on 17/10/2024.
//

#include "AdminHomeWindow.h"

#include <utility>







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
    homepageLayout->addWidget(welcomeLabel, 0, 0, 1, 3);
    homepageLayout->addWidget(modulesTable->GetBaseWidget(), 1, 0, 1, 1);
    homepageLayout->addWidget(groupsTable->GetBaseWidget(), 1, 1, 1, 1);
    homepageLayout->addWidget(conflictsTable->GetBaseWidget(), 1, 2, 1, 1);

    welcomeLabel->setObjectName("bannerLabel");
    welcomeLabel->setAlignment(Qt::AlignCenter);

    // Populate Tables
    modulesTable->PopulateTable();
    groupsTable->PopulateTable();
    conflictsTable->PopulateTable();

    // Modules View Edit Module Layout
    modulesPageLayout->addWidget(emBase->get(), 0, 1, 1, 1);
    emBase->layout->addWidget(emModuleLabel, 0, 0, 1, 3);
    emBase->layout->addWidget(emAddGroupLabel, 1, 0, 1, 1, Qt::AlignLeft);
    emBase->layout->addWidget(emGroupSelect, 1, 1, 1, 1, Qt::AlignJustify);
    emBase->layout->addWidget(emAddGroup, 1, 2, 1, 1);
    emBase->layout->addWidget(emCurrentModuleLead, 3, 0, 1, 3, Qt::AlignLeft);
    emBase->layout->addWidget(emModuleLead, 4, 0, 1, 1, Qt::AlignLeft);
    emBase->layout->addWidget(emModuleLeaderOptions, 4, 1, 1, 1, Qt::AlignJustify);
    emBase->layout->addWidget(emSetModuleLead, 4, 2, 1, 1);
    emBase->layout->addWidget(packingWidget, 10, 1, 1, 1);
    packingWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // Modules View Setup Widgets
    emModuleLabel->setObjectName("bannerLabel");
    emModuleLabel->setAlignment(Qt::AlignCenter);




    // connect functions
    QObject::connect(switchToHome, &QAction::triggered, [this]{Homepage();});
    QObject::connect(switchToModules, &QAction::triggered, [this]{ViewModules();});
    QObject::connect(switchToGroups, &QAction::triggered, [this]{ViewGroups();});
    QObject::connect(switchToConflicts, &QAction::triggered, [this]{ViewConflicts();});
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