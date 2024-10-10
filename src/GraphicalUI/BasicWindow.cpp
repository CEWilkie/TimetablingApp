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
    userOptions->addAction("Log Out");
    userOptions->addAction("Test");

    window->menuBar()->addMenu(userOptions);
    window->menuBar()->addAction("&Test");

    // add the window onto the window stack
    stackedWidget->addWidget(window);
}