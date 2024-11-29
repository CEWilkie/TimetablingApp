//
// Created by cew05 on 15/10/2024.
//

#include "UserAccount.h"

UserAccount::UserAccount(int _id, const std::string& _accountName, const std::string& _userFullName) {
    id = _id;
    accountName = _accountName;
    accountOwner = _userFullName;
};