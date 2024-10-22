
//
// Created by cew05 on 11/10/2024.
//

#ifndef TIMETABLINGAPP_MODULE_H
#define TIMETABLINGAPP_MODULE_H

#include <string>
#include <vector>

class Module {
    private:
        std::string moduleName {"Module_Name_Unset"};
        std::string moduleLeader {"Peter Blanchfield"};
        std::vector<std::string> moduleTeachers {moduleLeader};



    public:
        Module();

};


#endif //TIMETABLINGAPP_MODULE_H
