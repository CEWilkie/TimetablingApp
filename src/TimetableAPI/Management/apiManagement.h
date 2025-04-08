//
// Created by cew05 on 07/04/2025.
//

#ifndef TIMETABLINGAPP_APIMANAGEMENT_H
#define TIMETABLINGAPP_APIMANAGEMENT_H

namespace Timetabling::Modules {
    using namespace SQLiteInterface;

    // Module Retrieval / Creation
    ModifiableRecordPtr createModule(const std::string& _moduleName);
    RecordPtr removeModule(int _id);
    RecordPtr getModule(int _id);
    Records getModules();
    ModifiableRecordPtr getModifiable(const RecordPtr& _record);

    Records getStudentModules(int _studentID);
    Records getGroupModules(int _groupID);

    bool addModuleToGroup(const Record &_module, const Record &_group);
    bool removeModuleFromGroup(int _moduleID, int _groupID);
}

namespace Timetabling::Groups {
    using namespace SQLiteInterface;

    // Group Retrieval / Creation
    ModifiableRecordPtr createGroup(const std::string& _groupName);
    RecordPtr removeGroup(int _id);
    RecordPtr getGroup(int _id);
    Records getGroups();
    ModifiableRecordPtr getModifiable(const RecordPtr& _record);

    std::vector<Accounts::Student> getGroupStudents(int _groupID);
    bool addStudentsToGroup(std::vector<int> &_studentIDs, int _groupID);
    bool removeStudentsFromGroup(std::vector<int> &_studentIDs, int _groupID);
}

#endif //TIMETABLINGAPP_APIMANAGEMENT_H
