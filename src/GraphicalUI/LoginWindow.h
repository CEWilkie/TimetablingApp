//
// Created by cew05 on 10/10/2024.
//

#ifndef TIMETABLINGAPP_LOGINWINDOW_H
#define TIMETABLINGAPP_LOGINWINDOW_H

#include <QLineEdit>
#include <QLabel>

#include "BasicWindow.h"

class LoginWindow : public BasicWindow {
    private:
        QPushButton* loginButton = new QPushButton("Login");
        QPushButton* staffLogin = new QPushButton("Switch to Staff Login");
        QPushButton* studentLogin = new QPushButton("Switch to Student Login");
        QLabel* loginWelcomeLabel = new QLabel("Student Login");
        QLabel* usernameLabel = new QLabel("Username:");
        QLabel* passwordLabel = new QLabel("Password:");
        QLineEdit* usernameField = new QLineEdit;
        QLineEdit* passwordField = new QLineEdit;
        QLabel* userErrorNotifLabel = new QLabel;
        bool attemptLoginAsStaff = false;

        void UpdateUserNotifLabel(const QString& _notifString);

    public:
        LoginWindow();
        void SetupWindow() override;
        void CleanupWindow() override;

    public slots:
        void UserLogin();
        void SwitchLoginToType(char userType);
};

#endif //TIMETABLINGAPP_LOGINWINDOW_H
