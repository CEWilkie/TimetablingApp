//
// Created by cew05 on 15/10/2024.
//

#ifndef TIMETABLINGAPP_USERACCOUNT_H
#define TIMETABLINGAPP_USERACCOUNT_H

#include <string>

class UserAccount {
    private:
        int id = -1;
        std::string name {"User_Account_Name_Unset"};

    public:
        UserAccount(int _id, const std::string& _name);

        [[nodiscard]] std::string GetName() const {return name;}
        [[nodiscard]] int GetId() const {return id;}

};


#endif //TIMETABLINGAPP_USERACCOUNT_H
