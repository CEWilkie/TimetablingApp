//
// Created by cew05 on 14/04/2025.
//

#include "../ConsoleApplication.h"

#include <iostream>
using namespace Timetabling;

/*
 * Time
 */

cmdResult ConsoleApplication::cmdDateInfo(const Args&)
{
    using namespace Timetabling::Time;

    QDateTime now = makeSafeDate(nullptr);
    std::string dateNowStr = getLongDateString(now.date());
    std::string timeNowStr = getTimeString(now.time());

    int academicWeek = getAcademicWeek(&now);
    QDateTime academicYearStart = getAcademicStart(&now);
    std::string academicYearStartStr = Time::getLongDateString(academicYearStart.date());

    printf("Today is %s. Current Time: %s. The academic week is %d of the academic year beginning %s", dateNowStr.c_str(),
           timeNowStr.c_str(), academicWeek, academicYearStartStr.c_str());
    return CMD_OK;
}

/*
 * Account Login
 */

cmdResult ConsoleApplication::cmdAttemptLogin(const Args& _id)
{
    using namespace Timetabling::Accounts;

    // Requires argument
    if (_id.empty())
    {
        lastErrMsg = "Login requires a user ID (numerical or alphanumerical)";
        return CMD_FAIL;
    }

    std::string idStr = _id.front();

    if (idStr.length() < 2) {
        lastErrMsg = "Insufficient id length. Minimum length of 2 is required";
        return CMD_FAIL;
    }

    // if id is a pure numerical id -> student Login
    bool staffLogin = false;
    try {
        // Take substr from 1 to avoid student type prefix
        std::stoi(idStr.substr(1));
    }
    catch (std::invalid_argument&) { staffLogin = true; }

    // Retrieve password input
    std::string password;
    printf("Enter Password :");
    std::getline(std::cin, password);

    if (staffLogin)
    {
        // Attempt to find Staff with user and pass
        currentUser = staffAttemptLogin(idStr, password);
    }
    if (!staffLogin)
    {
        // Student login using int id, pass
        int id = std::stoi(idStr.substr(1));
        currentUser = studentAttemptLogin(idStr.substr(0, 1)[0], id, password);
    }

    if (currentUser == nullptr)
    {
        lastErrMsg = "Incorrect user or password provided";
        return CMD_FAIL;
    }

    // Success, welcome user and retrieve timetable sessions
    printf("Welcome, %s!", currentUser->accountOwner().c_str());
    ttblRefresh();

    if (!staffLogin)
    {
        auto modules = Modules::getStudentModules(currentUser->id());
        auto groups = Groups::getStudentGroups(currentUser->id());

        printf("\n%s", (modules.empty() ? "No Modules" : "Modules:\n"));
        for (auto& module : modules)
        {
            printf("\n%s id %d, ", module.name().c_str(), module.id());
        }

        printf("\n%s", (groups.empty() ? "No Groups" : "Groups:\n"));
        for (auto& group : groups)
        {
            printf("%s id %d, ", group.name().c_str(), group.id());
        }
    }


    return CMD_OK;
}

cmdResult ConsoleApplication::cmdLogout(const Args&)
{
    // Ensure timetabling information is cleared
    timetable.clearFilters();
    timetable.setAllSessions({});

    printf("Goodbye, %s!", currentUser->accountOwner().c_str());
    currentUser = nullptr;
    return CMD_OK;
}

cmdResult ConsoleApplication::cmdUpdatePassword(const Args& _newpass)
{
    if (currentUser == nullptr)
    {
        lastErrMsg = "You must be signed in first";
        return CMD_WARN;
    }

    if (_newpass.empty() || _newpass.front().empty())
    {
        lastErrMsg = "You must provide a new password";
        return CMD_FAIL;
    }

    if (!currentUser->setPassword(_newpass.front()))
    {
        lastErrMsg = currentUser->getError().second;
        return CMD_FAIL;
    }
    if (!currentUser->PushUpdate())
    {
        lastErrMsg = currentUser->getError().second;
        return CMD_FAIL;
    }

    printf("Password updated!");
    return CMD_OK;
}