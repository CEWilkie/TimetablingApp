//
// Created by cew05 on 14/04/2025.
//

#include "ConsoleApplication.h"

#include <iostream>

/*
 * Time
 */

cmdResult ConsoleApplication::cmdDateInfo(const std::string &)
{
    using namespace Timetabling::Time;

    QDateTime now = makeSafeDate(nullptr);
    QString dateNowStr = now.toString("dddd dd, MMM yyyy");
    QString timeNowStr = now.toString("HH:MM:SS");

    int academicWeek = getAcademicWeek(&now);
    QDateTime academicYearStart = getAcademicStart(&now);
    QString academicYearStartStr = academicYearStart.toString("dddd dd, MMM yyyy");

    printf("Today is %s. Current Time: %s. The academic week is %d of the academic year beginning %s", dateNowStr.toStdString().c_str(),
           timeNowStr.toStdString().c_str(), academicWeek, academicYearStartStr.toStdString().c_str());
    return CMD_OK;
}

/*
 * Account Login
 */

cmdResult ConsoleApplication::cmdAttemptLogin(const std::string &_id)
{
    using namespace Timetabling::Accounts;

    // Requires argument (len 2 includes N0 and staff users should have a higher min length anwyay)
    if (_id.length() < 2) {
        lastErrMsg = "Login requires a user ID (numerical or alphanumerical)";
        return CMD_FAIL;
    }

    // if id is a pure numerical id -> student Login
    bool staffLogin = false;
    try {
        // Take substr from 1 to avoid student type prefix
        std::stoi(_id.substr(1));
    }
    catch (std::invalid_argument&) { staffLogin = true; }

    // Retrieve password input
    std::string password;
    printf("Enter Password :");
    std::getline(std::cin, password);

    if (staffLogin)
    {
        // Attempt to find Staff with user and pass
        currentUser = staffAttemptLogin(_id, password);
    }
    if (!staffLogin)
    {
        // Student login using int id, pass
        int id = std::stoi(_id.substr(1));
        currentUser = studentAttemptLogin(id, password);
    }

    if (currentUser == nullptr)
    {
        lastErrMsg = "Incorrect user or password provided";
        return CMD_FAIL;
    }

    printf("Welcome, %s!", currentUser->accountOwner().c_str());
    return CMD_OK;
}

cmdResult ConsoleApplication::cmdLogout(const std::string &)
{
    printf("Goodbye, %s!", currentUser->accountOwner().c_str());
    currentUser = nullptr;
    return CMD_OK;
}

cmdResult ConsoleApplication::cmdUpdatePassword(const std::string &_newpass)
{
    if (currentUser == nullptr)
    {
        lastErrMsg = "You must be signed in first";
        return CMD_WARN;
    }

    if (_newpass.empty())
    {
        lastErrMsg = "You must provide a new password";
        return CMD_FAIL;
    }

    if (!currentUser->setPassword(_newpass))
    {
        lastErrMsg = currentUser->getError().second;
        return CMD_FAIL;
    }
    if (!currentUser->pushUpdate())
    {
        lastErrMsg = currentUser->getError().second;
        return CMD_FAIL;
    }

    printf("Password updated!");
    return CMD_OK;
}