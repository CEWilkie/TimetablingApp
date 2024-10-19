//
// Created by cew05 on 10/10/2024.
//

#ifndef TIMETABLINGAPP_ADMINISTRATOR_H
#define TIMETABLINGAPP_ADMINISTRATOR_H

#include "UserAccount.h"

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

class Administrator : public UserAccount {
    private:


    public:
        explicit Administrator(const std::string& _username);
};


#endif //TIMETABLINGAPP_ADMINISTRATOR_H
