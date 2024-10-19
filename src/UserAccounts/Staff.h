//
// Created by cew05 on 19/10/2024.
//

#ifndef TIMETABLINGAPP_STAFF_H
#define TIMETABLINGAPP_STAFF_H

#include "UserAccount.h"

class Staff : public UserAccount {
    private:

    public:
        explicit Staff(const std::string& _username);
};


#endif //TIMETABLINGAPP_STAFF_H
