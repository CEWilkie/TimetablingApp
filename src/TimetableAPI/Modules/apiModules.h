//
// Created by cew05 on 07/04/2025.
//

#ifndef TIMETABLINGAPP_APIMODULES_H
#define TIMETABLINGAPP_APIMODULES_H

namespace Timetabling::Modules {
    using namespace SQLiteInterface;

    class Module;
    typedef std::unique_ptr<Module> ModulePtr;
    typedef std::vector<Module> Modules;

    // Module Retrieval / Creation
    ModulePtr createModule(const std::string& _moduleName);
    ModulePtr removeModule(int _id);
    ModulePtr getModule(int _id);
    ModulePtr getModule(const std::string& _name);
    Modules getModules();

    Modules getStudentModules(int _studentID);
    Modules getGroupModules(int _groupID);

    bool addModuleToGroup(const Record &_module, const Record &_group);
    bool removeModuleFromGroup(int _moduleID, int _groupID);
}

#endif //TIMETABLINGAPP_APIMODULES_H
