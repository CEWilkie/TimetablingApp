//
// Created by cew05 on 10/10/2024.
//

#ifndef TIMETABLINGAPP_MAINWINDOW_H
#define TIMETABLINGAPP_MAINWINDOW_H

#include "BasicWindow.h"

class MainWindow : public BasicWindow {
    private:
        // Unique Window Widgets
        QPushButton* button = new QPushButton;

    public:
        MainWindow();

    public slots:

};

inline MainWindow* mainWindow {};

#endif //TIMETABLINGAPP_MAINWINDOW_H
