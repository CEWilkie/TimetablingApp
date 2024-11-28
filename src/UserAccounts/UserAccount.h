//
// Created by cew05 on 15/10/2024.
//

#ifndef TIMETABLINGAPP_USERACCOUNT_H
#define TIMETABLINGAPP_USERACCOUNT_H

#include <string>

class UserAccount {
    protected:
        int id {-1};
        std::string accountName {"User_Account_Name_Unset"};
        std::string userFullName {"User_FullName_Unset"};

    public:
        UserAccount(int _id, const std::string& _accountName, const std::string& _userFullName);

        // Account + User Info
        [[nodiscard]] int GetId() const {return id;}
        [[nodiscard]] std::string GetAccountName() const { return accountName; }
        [[nodiscard]] std::string GetUserFullName() const { return userFullName; }
};


#endif //TIMETABLINGAPP_USERACCOUNT_H
