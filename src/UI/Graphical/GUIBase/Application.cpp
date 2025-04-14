//
// Created by cew05 on 08/04/2025.
//

#include "Application.h"

#include "WindowStack.h"

#include <QFile>
#include <QIODevice>

Application::Application(int argc, char** argv) : QApplication(argc, argv) {
    // Open and apply the stylesheet to the Qt Widgets
    QFile stylesheet("../src/UI/Graphical/GUIBase/stylesheet.css");
    if (stylesheet.open(QIODevice::ReadOnly)) {
        QTextStream styleStream(&stylesheet);
        QString stylesheetString = styleStream.readAll();
        setStyleSheet(stylesheetString);
    } else {
        printf("failed to open css stylesheet.\n");
    }
}

Application::~Application() {
    // ensures that all window objects are destroyed before the application is destroyed
    // primarily to remove the appearance of any issues with QBasicTimer derived from QComboBox.
    windowStack.reset();
}