//
// Created by cew05 on 19/10/2024.
//

#include "Staff.h"

using namespace SQLiteInterface;

Staff::Staff(int _id, const std::string &_username, const std::string & _accountOwner, bool _admin)
        : UserAccount(_id, _username, _accountOwner) {
    admin = _admin;
    accountType = (admin) ? UserAccountType::admin : UserAccountType::staff;
}

/**
 * @brief
 * Function used to search user database for a particular username.
 * if the passwords match then return a Staff Account.
 *
 * @param _username username of staff account
 * @param _password an unencrypted password string to check against stored encrypted password
 */

std::unique_ptr<Staff> Staff::AttemptLogin(const std::string &_username, const std::string &_password) {

    Table::fieldNames fetch {"id", "username", "accountOwner", "isadmin"};
    Table::fields search {{"username", Types::exact}, {"password", Types::exact}};
    Table::values use {_username, EncryptString(_password)};

    Records records = STAFF.Fetch(fetch, search, use);

    // username or password not found / wrong
    if (records.empty())
        return nullptr;

    Table::values staffInfo = records[0].GetValues();
    return std::make_unique<Staff>(std::stoi(staffInfo[0]), staffInfo[1],
                                   staffInfo[2], (bool)std::stoi(staffInfo[3]));
}