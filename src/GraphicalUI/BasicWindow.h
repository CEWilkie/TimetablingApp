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
        QMainWindow* Window() {return window;}

    public slots:
        void LogOut();
};

/*
 * Used globally amongst the windows to interchange between UIs
 * ie Login Window -> Student Page -> Back to Login Window -> Admin Page
 */

inline std::unique_ptr<QStackedWidget> stackedWidget {}; // init null



#endif //TIMETABLINGAPP_BASICWINDOW_H
