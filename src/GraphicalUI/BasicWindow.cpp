//
// Created by cew05 on 10/10/2024.
//

#include "BasicWindow.h"
#include "WindowStack.h"

BasicWindow::BasicWindow() {
    // Set up window
    window->setWindowTitle("Qt Window");
    window->resize(500,500); // make stored vars

    // Window Layout
    window->setCentralWidget(centralWidget);
    centralWidget->setLayout(layout);

    // Set up universal menubar (may be disabled by some windows)
    userOptions->setTitle("&UserOptions");
    auto logout = new QAction("Log Out");
    auto userProfile = new QAction("User Profile");
    userOptions->addActions({userProfile, logout});

    window->menuBar()->addMenu(userOptions);
    window->menuBar()->addAction("&Test");

    // Connect menubar functions
    QObject::connect(logout, &QAction::triggered, [this]{LogOut();});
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

void BasicWindow::SetAccount(UserAccount *_account) {
    if (_account == nullptr) {
        // run window cleanup -> return to defaults. Effectively sign out
        CleanupWindow();
        return;
    }

    if (userAccount == nullptr || userAccount->GetId() != _account->GetId()) {
        userAccount = _account;
        SetupWindow();
    }
}