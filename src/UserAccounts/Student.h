//
// Created by cew05 on 10/10/2024.
//

#ifndef TIMETABLINGAPP_STUDENT_H
#define TIMETABLINGAPP_STUDENT_H

#include <string>
#include <vector>
#include <memory>

#include "UserAccount.h"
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
        int groupID {-1};
        double attendance {100.0}; // lim to 0->100

    public:
        Student(char _type, int _id, const std::string& _name);
        ~Student() = default;

        // Student Group

        // Retrieve Student Info
        [[nodiscard]] char GetType() const { return studentType; }


        // Student Account Management
        typedef std::vector<Student> list;
        static std::unique_ptr<Student> AttemptLogin(int _id, const std::string& _password);
};


#endif //TIMETABLINGAPP_STUDENT_H
