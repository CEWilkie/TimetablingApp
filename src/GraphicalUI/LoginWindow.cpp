//
// Created by cew05 on 10/10/2024.
//

#include "LoginWindow.h"
#include "WindowStack.h"

LoginWindow::LoginWindow() : BasicWindow() {
    // No need for user to access this from login screen
    window->menuBar()->hide();

    // add widgets into layout positions
    layout->rowStretch(1);
    layout->addWidget(usernameLabel, 0, 0);
    layout->addWidget(passwordLabel, 1, 0);
    layout->addWidget(usernameField, 0, 1);
    layout->addWidget(passwordField, 1, 1);
    layout->addWidget(loginButton, 2, 0, 1, 2);
    layout->addWidget(userErrorNotifLabel, 3, 0, 1, 2);


    // additional widget setup
    usernameField->setMaximumWidth(200);
    usernameField->setPlaceholderText("username. . .");
    passwordField->setMaximumWidth(200);
    passwordField->setPlaceholderText("password. . .");
    passwordField->setEchoMode(QLineEdit::Password);

    userErrorNotifLabel->setAlignment(Qt::AlignmentFlag::AlignJustify);
    userErrorNotifLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);

    // Connect widgets to functions with lambda [this]{func();} or std::bind(&this::func, this)
    QObject::connect(loginButton, &QPushButton::clicked, [this] { AttemptLogin(); });
    QObject::connect(usernameField, &QLineEdit::returnPressed, [this]{AttemptLogin();});
    QObject::connect(passwordField, &QLineEdit::returnPressed, [this]{AttemptLogin();});
}

void LoginWindow::UpdateUserNotifLabel(const QString& _notifString) {
    userErrorNotifLabel->setText(_notifString);
}

void LoginWindow::AttemptLogin() {
    QString userErrorPrompt = "";
    if (usernameField->text().isEmpty() || passwordField->text().isEmpty()) {
        passwordField->setFocus();
        return UpdateUserNotifLabel("Please enter a username and password into the provided fields.");
    }

    if (usernameField->text().toLower() != "n1189434" || passwordField->text().toLower() != "skooby1234") {
        passwordField->setFocus();
        return UpdateUserNotifLabel("Username or Password is incorrect. Please try again.");
    }

    // checks passed, user logs in, clear inputs should user return to window
    usernameField->setText("");
    passwordField->setText("");

    // later split login type depending upon username
    windowStack->SwitchWindow(WINDOWID::STUDENTHOME);
    BasicWindow* window = windowStack->GetWindow(WINDOWID::STUDENTHOME);
    window->SetupWindow();
}

void LoginWindow::SetupWindow() {

}

void LoginWindow::CleanupWindow() {

}