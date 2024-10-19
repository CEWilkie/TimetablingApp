//
// Created by cew05 on 15/10/2024.
//

#ifndef TIMETABLINGAPP_USERACCOUNT_H
#define TIMETABLINGAPP_USERACCOUNT_H

#include <string>

class UserAccount {
    private:
        std::string id = "";
        std::string name {"User_Account_Name_Unset"};

    public:
        UserAccount(const std::string& _id, const std::string& _name);

        [[nodiscard]] std::string GetName() const {return name;}
        [[nodiscard]] std::string GetId() const {return id;}

};


#endif //TIMETABLINGAPP_USERACCOUNT_H
