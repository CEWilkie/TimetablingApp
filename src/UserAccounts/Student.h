//
// Created by cew05 on 10/10/2024.
//

#ifndef TIMETABLINGAPP_STUDENT_H
#define TIMETABLINGAPP_STUDENT_H

#include <string>
#include <vector>

#include "UserAccount.h"
#include "../Timetabling/Group.h"
#include "Encryption.h"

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

        // Student Account Management
        typedef std::vector<Student> list;
        static std::unique_ptr<Student> AttemptLogin(int _id, const std::string& _password);
        static bool CreateAccount(char _type, const std::string& _name, const std::string& _password);
        static bool DeleteAccount(int _id);
        static bool UpdateAccount(int _id, char _newType, const std::string& _newName, int _newGroupID = -1);
        static list FetchAccounts(const std::string& _id, const std::string& _type, int _group, int _maxReturn = 100);
};


#endif //TIMETABLINGAPP_STUDENT_H
