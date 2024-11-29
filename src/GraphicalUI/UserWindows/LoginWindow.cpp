//
// Created by cew05 on 10/10/2024.
//

#include "LoginWindow.h"
#include "WindowStack.h"
#include "../../UserAccounts/Staff.h"
#include "../../UserAccounts/Student.h"

LoginWindow::LoginWindow() : BasicWindow() {
    // No need for user to access menubar from login screen
    window->menuBar()->hide();

    // add widgets into layout positions
    homepageLayout->rowStretch(1);
    homepageLayout->addWidget(loginWelcomeLabel, 0, 0, 1, 3, Qt::AlignJustify);
    homepageLayout->addWidget(usernameLabel, 1, 0, Qt::AlignRight);
    homepageLayout->addWidget(passwordLabel, 2, 0, Qt::AlignRight);
    homepageLayout->addWidget(usernameField, 1, 1, Qt::AlignJustify);
    homepageLayout->addWidget(passwordField, 2, 1, Qt::AlignJustify);
    homepageLayout->addWidget(loginButton, 3, 1, 1, 1, Qt::AlignJustify);
    homepageLayout->addWidget(userErrorNotifLabel, 4, 0, 1, 3);
    homepageLayout->addWidget(staffLogin, 5, 1, 1, 1, Qt::AlignJustify);
    homepageLayout->addWidget(studentLogin, 6, 1, 1, 1, Qt::AlignJustify);

    // additional widget setup
    usernameField->setFixedSize(200, 20);
    usernameField->setPlaceholderText("username. . .");
    passwordField->setFixedSize(200, 20);
    passwordField->setPlaceholderText("password. . .");
    passwordField->setEchoMode(QLineEdit::Password);

    loginButton->setFixedSize(passwordField->size());
    staffLogin->setFixedSize(passwordField->size());
    studentLogin->setFixedSize(passwordField->size());

    userErrorNotifLabel->setObjectName("userErrorNotifLabel");
    userErrorNotifLabel->setAlignment(Qt::AlignmentFlag::AlignJustify);
    userErrorNotifLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // Connect widgets to functions with lambda [this]{func();} aka std::bind(&this::func, this)
    QObject::connect(loginButton, &QPushButton::clicked, [this] { UserLogin(); });
    QObject::connect(usernameField, &QLineEdit::returnPressed, [this]{ UserLogin();});
    QObject::connect(passwordField, &QLineEdit::returnPressed, [this]{ UserLogin();});
    QObject::connect(staffLogin, &QPushButton::clicked, [this]{ SwitchLoginToType('a');});
    QObject::connect(studentLogin, &QPushButton::clicked, [this]{ SwitchLoginToType('s');});
}

void LoginWindow::UpdateUserNotifLabel(const QString& _notifString) {
    userErrorNotifLabel->setText(_notifString);
}

void LoginWindow::UserLogin() {
    // Clear any previous errors
    UpdateUserNotifLabel("");

    // Missing input error
    if (usernameField->text().isEmpty() || passwordField->text().isEmpty()) {
        passwordField->setFocus();
        UpdateUserNotifLabel("Please enter a username and password into the provided fields.");
        passwordField->clear();
        return;
    }

    std::unique_ptr<UserAccount> user {};
    if (attemptLoginAsStaff) {
        std::string username = usernameField->text().toStdString();
        std::string password = passwordField->text().toStdString();
        user = Staff::AttemptLogin(username, password);
    }
    else {
        // substr the username to fetch student id
        std::string idStr = usernameField->text().toStdString().substr(1, std::string::npos);
        std::string password = passwordField->text().toStdString();
        int id;

        try {
            // convert to int
            id = std::stoi(idStr);
        } catch (std::exception& e) {
            // invalid id entered (nan)
            UpdateUserNotifLabel("Invalid UserID format. Format of 'N1234567' required.");
            passwordField->clear();
            return;
        }

        user = Student::AttemptLogin(id, password);
    }

    if (user == nullptr) {
        // failed login
        UpdateUserNotifLabel("Invalid username or password, please try again.");
        passwordField->clear();
        return;
    }

    // checks passed, user logs in, clear inputs should user return to window
    usernameField->setText("");
    passwordField->setText("");

    WINDOWID userWindow = WINDOWID::ADMINHOME;
    if (user->GetAccountType() == UserAccountType::student)
        userWindow = WINDOWID::STUDENTHOME;
    else if (user->GetAccountType() == UserAccountType::student)

    WINDOWID userWindow = (user->GetAccountType() == UserAccountType::student) ? WINDOWID::STUDENTHOME : WINDOWID::ADMINHOME;

    // later split login type depending upon username
    windowStack->SwitchWindow(userWindow);
    BasicWindow* window = windowStack->GetWindow(userWindow);
    window->SetAccount(*user);
    window->SetupWindow();
}


void LoginWindow::SwitchLoginToType(char userType) {
    // switch to admin login
    if (userType == 'a') {
        attemptLoginAsStaff = true;
        loginWelcomeLabel->setText("Staff Login");
    }
    else {
        attemptLoginAsStaff = false;
        loginWelcomeLabel->setText("Student Login");
    }
}


void LoginWindow::SetupWindow() {

}

void LoginWindow::CleanupWindow() {

}