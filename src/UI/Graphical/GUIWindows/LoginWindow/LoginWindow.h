//
// Created by cew05 on 10/10/2024.
//

#ifndef TIMETABLINGAPP_LOGINWINDOW_H
#define TIMETABLINGAPP_LOGINWINDOW_H

#include "../../GUIBase/BasicWindow.h"

#include <QPushButton>
#include <QLabel>
#include <QLineEdit>

class LoginWindow : public BasicWindow {
    public:
        LoginWindow();
        void SetupWindow() override;
        void CleanupWindow() override;

    public slots:
        void UserLogin();
        void SwitchLoginToType(char userType);

    private:
        QPushButton* loginButton = new QPushButton("Login", cwHomepage);
        QPushButton* staffLogin = new QPushButton("Switch to Staff Login", cwHomepage);
        QPushButton* studentLogin = new QPushButton("Switch to Student Login", cwHomepage);
        QLabel* loginWelcomeLabel = new QLabel("Student Login", cwHomepage);
        QLabel* usernameLabel = new QLabel("Username:", cwHomepage);
        QLabel* passwordLabel = new QLabel("Password:", cwHomepage);
        QLineEdit* usernameField = new QLineEdit(cwHomepage);
        QLineEdit* passwordField = new QLineEdit(cwHomepage);
        QLabel* userErrorNotifLabel = new QLabel(cwHomepage);
        bool attemptLoginAsStaff = false;

        void UpdateUserNotifLabel(const QString& _notifString);

};

#endif //TIMETABLINGAPP_LOGINWINDOW_H
