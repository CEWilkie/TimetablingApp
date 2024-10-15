//
// Created by cew05 on 15/10/2024.
//

#ifndef TIMETABLINGAPP_USERACCOUNT_H
#define TIMETABLINGAPP_USERACCOUNT_H

#include <string>

class UserAccount {
    private:
        int id {1189434};
        std::string name {"User_Account_Name_Unset"};

    public:
        UserAccount();

        std::string GetName() {return name;}
        int GetId() {return id;}

};


#endif //TIMETABLINGAPP_USERACCOUNT_H
