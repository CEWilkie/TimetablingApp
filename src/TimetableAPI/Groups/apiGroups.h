//
// Created by cew05 on 08/04/2025.
//

#ifndef TIMETABLINGAPP_APIGROUPS_H
#define TIMETABLINGAPP_APIGROUPS_H

namespace Timetabling::Groups {
    using namespace SQLiteInterface;

    class Group;
    typedef std::unique_ptr<Group> GroupPtr;
    typedef std::vector<Group> Groups;

    // Group Retrieval / Creation
    GroupPtr createGroup(const std::string& _groupName);
    GroupPtr removeGroup(int _id);
    GroupPtr getGroup(int _id);
    GroupPtr getGroup(const std::string& _name);
    GroupPtr getStudentGroup(int _studentID);
    Groups getGroups();

    Groups getModuleGroups(int _moduleID);
    Accounts::Students getGroupStudents(int _groupID);
    bool addStudentsToGroup(std::vector<int> &_studentIDs, int _groupID);
    bool removeStudentsFromGroup(std::vector<int> &_studentIDs, int _groupID);
}

#endif //TIMETABLINGAPP_APIGROUPS_H
