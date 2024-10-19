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
    cwHomepage->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    centralWidget->addWidget(cwHomepage);
    centralWidget->setCurrentWidget(cwHomepage);

    // Set up universal menubar (may be disabled by some windows)
    userOptions->setTitle("&UserOptions");
    auto homepage = new QAction("Home");
    auto logout = new QAction("Log Out");
    userOptions->addActions({homepage, logout});

    window->menuBar()->addMenu(userOptions);

    // Connect menubar functions
    QObject::connect(homepage, &QAction::triggered, [this]{Homepage();});
    QObject::connect(logout, &QAction::triggered, [this]{LogOut();});
}

BasicWindow::~BasicWindow() {
    // cascading delete of all child widgets to free memory
    delete window;
}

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