//
// Created by cew05 on 10/10/2024.
//

#ifndef TIMETABLINGAPP_BASICWINDOW_H
#define TIMETABLINGAPP_BASICWINDOW_H

#include <QMainWindow>
#include <QMenuBar>
#include <QPushButton>
#include <QStackedWidget>
#include <QGridLayout>
#include <QException>

#include "../UserAccounts/UserAccount.h"

/*
 *
 */

class BasicWindow {
    protected:
        // Universal Window Body objects
        std::unique_ptr<QMainWindow> window = std::make_unique<QMainWindow>();
        QStackedWidget* centralWidget = new QStackedWidget(window.get());

        // Homepage
        QWidget* cwHomepage = new QWidget(centralWidget);
        QGridLayout* homepageLayout = new QGridLayout(cwHomepage);

        // Menubar
        QMenu* userOptions = new QMenu(window->menuWidget());

        // User Account associated with the window login instance
        UserAccount* userAccount {};

    public:
        BasicWindow();
        ~BasicWindow();

        virtual void SetupWindow();
        virtual void CleanupWindow();

        void SetAccount(UserAccount* _account);

        [[nodiscard]] QMainWindow* Window() const {return window.get();}

    public slots:
        virtual void Homepage();
        void LogOut();
};

#endif //TIMETABLINGAPP_BASICWINDOW_H
