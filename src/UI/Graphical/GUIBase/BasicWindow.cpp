//
// Created by cew05 on 10/10/2024.
//

#include "BasicWindow.h"
#include "WindowStack.h"
#include "TimetableAPI.h"

BasicWindow::BasicWindow() {
    // Set up window
    window->setWindowTitle("Qt Window");

    // Window Layout
    window->setCentralWidget(centralWidget);
    cwHomepage->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    centralWidget->addWidget(cwHomepage);
    centralWidget->setCurrentWidget(cwHomepage);
    centralWidget->setMinimumSize(1000, 700);

    // Set up universal menubar (may be disabled by some windows)
    userOptions->setTitle("&UserOptions");
    auto homepage = new QAction("Home", userOptions);
    auto logout = new QAction("Log Out", userOptions);
    userOptions->addActions({homepage, logout});

    window->menuBar()->addMenu(userOptions);

    // Connect menubar functions
    QObject::connect(homepage, &QAction::triggered, [this]{Homepage();});
    QObject::connect(logout, &QAction::triggered, [this]{LogOut();});
}

BasicWindow::~BasicWindow() = default;

void BasicWindow::Homepage() {
    centralWidget->setCurrentWidget(cwHomepage);
}

void BasicWindow::LogOut() {
    windowStack->SwitchWindow(WINDOWID::LOGIN);

    // clear stored information
    // ...
}

void BasicWindow::SetupWindow() {
    printf("Base Setup\n");
}

void BasicWindow::CleanupWindow() {
    printf("Base Cleanup\n");
}

void BasicWindow::SetAccount(Timetabling::Accounts::User* _account) {
    // run window cleanup -> return to defaults. Effectively sign out
    CleanupWindow();

    if (userAccount == nullptr || userAccount->id() != _account->id()) {
        userAccount = std::make_unique<Timetabling::Accounts::User>(*_account);
        SetupWindow();
    }
}