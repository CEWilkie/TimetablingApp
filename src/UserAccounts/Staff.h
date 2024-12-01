//
// Created by cew05 on 19/10/2024.
//

#ifndef TIMETABLINGAPP_STAFF_H
#define TIMETABLINGAPP_STAFF_H

#include <vector>
#include <memory>

#include "UserAccount.h"
#include "Encryption.h"

/*
 * Admin User Capabilities (Core Features):
1. Add, edit, and delete modules.
2. Add, edit, and delete student groups.
3. Define and manage types of sessions (e.g., lectures, labs).
4. Register students and assign them to groups.
5. Register lecturers and assign them to modules and sessions.
6. Add, edit, and delete rooms (lecture halls, labs, etc.).
7. Create and update timetables by week number for each academic year (Week 1 to Week 53).
8. Search for timetable conflicts (Advanced Feature).
 */

/*
 * Staff User Capabilities (Core Features):
 */

class Staff : public UserAccount {
    private:
        bool admin {false};

    public:
        explicit Staff(int _id, const std::string& _username, const std::string & _accountOwner, bool _admin);

        // Staff Account Management
        typedef std::vector<Staff> list;
        static std::unique_ptr<Staff> AttemptLogin(const std::string &_username, const std::string& _password);
};


#endif //TIMETABLINGAPP_STAFF_H
