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
        QLabel* usernameLabel = new QLabel("Username:");
        QLabel* passwordLabel = new QLabel("Password:");
        QLineEdit* usernameField = new QLineEdit;
        QLineEdit* passwordField = new QLineEdit;
        QLabel* userErrorNotifLabel = new QLabel;

        void UpdateUserNotifLabel(const QString& _notifString);

    public:
        LoginWindow();
        void SetupWindow() override;
        void CleanupWindow() override;

    public slots:
        void AttemptLogin();
};

#endif //TIMETABLINGAPP_LOGINWINDOW_H
