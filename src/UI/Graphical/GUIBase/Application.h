//
// Created by cew05 on 08/04/2025.
//

#ifndef TIMETABLINGAPP_APPLICATION_H
#define TIMETABLINGAPP_APPLICATION_H

#include <QApplication>

class Application : public QApplication {
    public:
        Application(int argc, char** argv);
        ~Application() override;
};


#endif //TIMETABLINGAPP_APPLICATION_H
