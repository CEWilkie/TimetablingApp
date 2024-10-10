//
// Created by cew05 on 10/10/2024.
//

#ifndef TIMETABLINGAPP_LOGINWINDOW_H
#define TIMETABLINGAPP_LOGINWINDOW_H

#include <QLineEdit>
#include "BasicWindow.h"

class LoginWindow : public BasicWindow {
    private:
        QPushButton swap;
        QLineEdit* usernameField = new QLineEdit;
        QLineEdit* passwordField = new QLineEdit;

    public:
        LoginWindow();

    public slots:
        static void AttemptLogin();
};

inline LoginWindow* logInWindow {};

#endif //TIMETABLINGAPP_LOGINWINDOW_H
