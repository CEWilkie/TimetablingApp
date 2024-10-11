//
// Created by cew05 on 10/10/2024.
//

#include "BasicWindow.h"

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

    // add the window onto the window stack
    stackedWidget->addWidget(window);
}

void BasicWindow::LogOut() {
    stackedWidget->setCurrentIndex(1);

    // clear stored information
    // ...
}