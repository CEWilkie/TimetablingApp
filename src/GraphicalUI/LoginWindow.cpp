//
// Created by cew05 on 10/10/2024.
//

#include "LoginWindow.h"

LoginWindow::LoginWindow() : BasicWindow() {
    // No need for user to access this from login screen
    window->menuBar()->hide();

    layout->addWidget(usernameField, 0, 0);
    layout->addWidget(passwordField, 1, 0);
    layout->addWidget(&swap, 2, 0);

    QObject::connect(&swap, &QPushButton::clicked, AttemptLogin);
}

void LoginWindow::AttemptLogin() {
    stackedWidget->setCurrentIndex(0);
}