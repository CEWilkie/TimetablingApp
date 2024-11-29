//
// Created by cew05 on 19/10/2024.
//

#include "Staff.h"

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

    SQLite login;
    if (login.OpenDatabase(db::users, SQLITE_OPEN_READONLY) != SQLITE_OK) {
        printf("FAILED TO OPEN DB USERS: %s.\n", login.GetLatestError().second.c_str());
        return nullptr;
    }

    std::string search = "select id, username, accountOwner, isadmin, password from Staff where username = '" + _username + "';";

    if (login.ExecuteUnchecked(search) != SQLITE_OK) {
        printf("FAILED TO EXECUTE STAFF SEARCH: %s\n", login.GetLatestError().second.c_str());
        return nullptr;
    }

    auto records = login.GetRecords();
    if (records.empty()) return nullptr;                                            // username not found
    if (records[0].columnData[4] != EncryptString(_password)) return nullptr;    // password incorrect

    auto staffInfo = records[0].columnData;
    return std::make_unique<Staff>(std::stoi(staffInfo[0]), staffInfo[1],
                                   staffInfo[2], (bool)std::stoi(staffInfo[3]));
}

/**
 * @brief
 * Staff Account Creation
 *
 * @returns true if the operation was successful
 *
 * @param _userName is the account userName
 * @param _owner is the full name of the account owner
 * @param _admin toggle for if the account has admin permissions
 * @param _password is an unencrypted string password for an account. Defaults to "password1"
 */

bool Staff::CreateAccount(const std::string& _userName, const std::string& _owner, bool _admin, const std::string& _password) {
    SQLite users;
    if (users.OpenDatabase(db::users, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB USERS: %s\n", users.GetLatestError().second.c_str());
        return false;
    }

    std::string createStaff = "insert into Staff (username, accountOwner, isadmin, password) values ("
                              "'" + _userName + "', '" + _owner + "', '" + std::to_string(_admin) +
                              "','" + EncryptString(_password) + "')";

    // TODO: EXECUTE UNCHECKED IS USED! UNSAFE!
    if (users.ExecuteUnchecked(createStaff) != SQLITE_OK) {
        printf("FAILED TO CREATE STAFF: %s\n", users.GetLatestError().second.c_str());
    }

    return true;
}

bool Staff::DeleteAccount(int _id) {
    SQLite users;
    if (users.OpenDatabase(db::users, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB USERS: %s\n", users.GetLatestError().second.c_str());
        return false;
    }

    std::string deleteStudent = "delete from Staff where id = " + std::to_string(_id);

    // TODO: EXECUTE UNCHECKED IS USED! UNSAFE!
    if (users.ExecuteUnchecked(deleteStudent) != SQLITE_OK) {
        printf("FAILED TO DELETE STAFF: %s\n", users.GetLatestError().second.c_str());
        return false;
    }

    return true;
}

bool Staff::UpdateAccount(int _id, const std::string &_newUserName, const std::string &_newOwner, bool _newAdmin) {
    SQLite users;
    if (users.OpenDatabase(db::users, SQLITE_OPEN_READWRITE) != SQLITE_OK) {
        printf("FAILED TO OPEN DB USERS: %s\n", users.GetLatestError().second.c_str());
        return false;
    }

    std::string updateStudent = "update Staff set username = '" + _newUserName + "', accountOwner = '" + _newOwner +
                                "', admin = " + std::to_string(_newAdmin) + " where id = " + std::to_string(_id);

    // TODO: EXECUTE UNCHECKED IS USED! UNSAFE!
    if (users.ExecuteUnchecked(updateStudent) != SQLITE_OK) {
        printf("FAILED TO UPDATE STAFF: %s\n", users.GetLatestError().second.c_str());
        return false;
    }

    return true;
}

/**
 * @brief
 *
 */

Staff::list Staff::FetchAccounts(const std::string& _userName, const std::string& _accountOwner, int _admin, int _maxReturn) {

    SQLite users;
    if (users.OpenDatabase(db::users, SQLITE_OPEN_READONLY) != SQLITE_OK) {
        printf("FAILED TO OPEN DB USERS: %s\n", users.GetLatestError().second.c_str());
        return {};
    }

    std::string queryStaff = "select id, username, accountOwner, isadmin from Staff where "
                             "username like '" + _userName + "' || '%' and "
                             "accountOwner like '" + _accountOwner + "' || '%'";

    if (_admin != -1) {
        queryStaff += " and isadmin = " + std::to_string(_admin);
    }

    // TODO: Execute Unchecked is unsafe
    if (users.ExecuteUnchecked(queryStaff) != SQLITE_OK) {
        printf("FAILED TO RETRIEVE STAFF DATA: %s\n", users.GetLatestError().second.c_str());
        return {};
    }

    // Give warning about high limit value -> could cause issues with data stores if putting into StatusList
    if (_maxReturn > 100) printf("Warning: High Student Account Return Limit");

    // ensure minimum of 1 maxReturn
    _maxReturn = std::max(_maxReturn, 1);

    Staff::list list;
    for ( const auto& record : users.GetRecords()) {
        list.emplace_back(std::stoi(record.columnData[0]), record.columnData[1],
                          record.columnData[2], (bool)std::stoi(record.columnData[3]));

        _maxReturn--;
        if (_maxReturn <= 0) break;
    }

    return list;
}