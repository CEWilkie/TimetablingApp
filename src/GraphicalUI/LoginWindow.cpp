//
// Created by cew05 on 10/10/2024.
//

#include "LoginWindow.h"
#include "WindowStack.h"
#include "../UserAccounts/AccountManager.h"

LoginWindow::LoginWindow() : BasicWindow() {
    // No need for user to access this from login screen
    window->menuBar()->hide();

    // add widgets into layout positions
    homepageLayout->rowStretch(1);
    homepageLayout->addWidget(usernameLabel, 0, 0);
    homepageLayout->addWidget(passwordLabel, 1, 0);
    homepageLayout->addWidget(usernameField, 0, 1);
    homepageLayout->addWidget(passwordField, 1, 1);
    homepageLayout->addWidget(loginButton, 2, 0, 1, 2);
    homepageLayout->addWidget(userErrorNotifLabel, 3, 0, 1, 2);

    // additional widget setup
    usernameField->setMaximumWidth(200);
    usernameField->setPlaceholderText("username. . .");
    passwordField->setMaximumWidth(200);
    passwordField->setPlaceholderText("password. . .");
    passwordField->setEchoMode(QLineEdit::Password);

    userErrorNotifLabel->setAlignment(Qt::AlignmentFlag::AlignJustify);
    userErrorNotifLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);

    // Connect widgets to functions with lambda [this]{func();} or std::bind(&this::func, this)
    QObject::connect(loginButton, &QPushButton::clicked, [this] { UserLogin(); });
    QObject::connect(usernameField, &QLineEdit::returnPressed, [this]{ UserLogin();});
    QObject::connect(passwordField, &QLineEdit::returnPressed, [this]{ UserLogin();});
}

void LoginWindow::UpdateUserNotifLabel(const QString& _notifString) {
    userErrorNotifLabel->setText(_notifString);
}

void LoginWindow::UserLogin() {
    QString userErrorPrompt = "";
    if (usernameField->text().isEmpty() || passwordField->text().isEmpty()) {
        passwordField->setFocus();
        return UpdateUserNotifLabel("Please enter a username and password into the provided fields.");
    }

    // fetch user type from start of username, and substr the remainder as the user id
    std::string userType;
    int id;
    try {
        userType = (char)tolower(usernameField->text().toStdString()[0]);
        id = std::stoi(usernameField->text().toStdString().substr(1, std::string::npos));
    } catch (std::exception &e) {
        usernameField->setFocus();
        return UpdateUserNotifLabel("Invalid username format.");
    }

    UserAccount* user = AttemptLogin(userType, id, passwordField->text().toStdString());
    if (user != nullptr) {
        // checks passed, user logs in, clear inputs should user return to window
        usernameField->setText("");
        passwordField->setText("");

        WINDOWID userWindow = (userType == "n") ? WINDOWID::STUDENTHOME : WINDOWID::ADMINHOME;

        // later split login type depending upon username
        windowStack->SwitchWindow(userWindow);
        BasicWindow* window = windowStack->GetWindow(userWindow);
        window->SetAccount(user);
        window->SetupWindow();
    }

    // failed login
    UpdateUserNotifLabel("Invalid username or password, please try again.");
}

void LoginWindow::SetupWindow() {

}

void LoginWindow::CleanupWindow() {

}