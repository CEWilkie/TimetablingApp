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

/*
 *
 */

class BasicWindow {
    protected:
        // Universal Window Body objects
        QMainWindow* window = new QMainWindow;
        QWidget* centralWidget = new QWidget(window);
        QGridLayout* layout = new QGridLayout(centralWidget);

        // Menubar
        QMenu* userOptions = new QMenu;

    public:
        explicit BasicWindow();

        virtual void SetupWindow();
        virtual void CleanupWindow();

        [[nodiscard]] QMainWindow* Window() const {return window;}

    public slots:
        void LogOut();
};

#endif //TIMETABLINGAPP_BASICWINDOW_H
