//
// Created by cew05 on 10/10/2024.
//

#ifndef TIMETABLINGAPP_STUDENT_H
#define TIMETABLINGAPP_STUDENT_H

#include <string>
#include <vector>

#include "UserAccount.h"
#include "../Timetabling/Group.h"

/*
 * Student User Capabilities (Core Features):
1. View timetables.
2. Search timetables by week number, module name, room, and lecturer (Advanced Feature).
3. Export the timetable to CSV/Excel file (Advanced Feature).
 */

class Student : public UserAccount {
    private:
        char studentType {'n'};
        Group* group {};
        double attendance {100.0}; // lim to 0->100

    public:
        Student(char _type, int _id, const std::string& _name);
        ~Student() = default;

        // Student Group
        void SetGroup(Group* _studentGroup) { group = _studentGroup; };

        // Retrieve Student Info
        [[nodiscard]] char GetType() const { return studentType; }
        [[nodiscard]] Group* GetGroup() const { return group; }
        [[nodiscard]] ttbl::modules GetModules() const { return group->GetModules(); }
};


typedef std::vector<Student> studentList;

/**
 *
 */

inline studentList FetchStudentAccounts(const std::string& _id, const std::string& _type, int _group, int _maxReturn = 100) {
    studentList list;

    std::string query = "select Student.type, Student.id, Student.name, Student.groupID from Student"
                        " where Student.type = '" + _type + "'";

    if (!_id.empty()){
        query += " and Student.id like '" + _id + "' || '%'";
    }

    // TODO: Search Students by Group
    // TODO: Execute Unchecked is unsafe

    SQLite users;
    if (users.OpenDatabase(db::users, SQLITE_OPEN_READONLY) != SQLITE_OK) {
        printf("FAILED TO OPEN DB::USERS: %s\n", users.GetLatestError().second.c_str());
        return {};
    }

    if (users.AttachDatabase(db::timetable, "ttbl") != SQLITE_OK) {
        printf("FAILED TO ATTACH DB::TIMETABLE: %s\n", users.GetLatestError().second.c_str());
        return {};
    }

    if (users.ExecuteUnchecked(query) != SQLITE_OK) {
        printf("FAILED TO RETRIEVE STUDENT DATA: %s\n", users.GetLatestError().second.c_str());
        return {};
    }

    // Give warning about high limit value -> could cause issues with data stores if putting into StatusList
    if (_maxReturn > 100) printf("Warning: High Student Account Return Limit");

    // ensure minimum of 1 maxReturn
    _maxReturn = std::max(_maxReturn, 1);

    for ( const auto& record : users.GetRecords()) {
        list.emplace_back(record.columnData[0][0], std::stoi(record.columnData[1]),
                          record.columnData[2]);

        _maxReturn--;
        if (_maxReturn <= 0) break;
    }

    return list;
}

#endif //TIMETABLINGAPP_STUDENT_H
