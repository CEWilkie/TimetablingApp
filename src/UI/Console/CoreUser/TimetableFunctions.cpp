//
// Created by cew05 on 14/04/2025.
//

#include "../ConsoleApplication.h"

#include <fstream>

using namespace Timetabling;

/*
 * Timetable Functionality
 */

Timetable::Timetable ConsoleApplication::timetable = Timetable::Timetable({});

cmdResult ConsoleApplication::cmdTimetable(const Args& _args)
{
    // user must be logged in
    if (currentUser == nullptr) {
        lastErrMsg = "You must be logged in to use this command";
        return CMD_FAIL;
    }

    // Requires mode
    if (hasArgument(_args, "mode", 0) != CMD_OK) return CMD_FAIL;
    std::string mode = _args[0];

    if (mode != "view" && mode != "filter" && mode != "week" && mode != "export") {
        lastErrMsg = "Argument mode must be one of <view>, <filter>, <week>, <export>";
        return CMD_FAIL;
    }

    Args args = _args;
    args.erase(args.begin(), args.begin()+1);

    if (mode == "view") return ttblView(args);
    if (mode == "filter") return ttblFilter(args);
    if (mode == "week") return ttblWeek(args);
    if (mode == "export") return ttblExport(args);
}

cmdResult ConsoleApplication::ttblRefresh()
{
    // Get all sessions for current user
    Sessions::Sessions allSessions;
    if (currentUser->userType() == Timetabling::Accounts::User::student)
        allSessions = Sessions::getStudentSessions(currentUser->id());
    else if (currentUser->userType() == Timetabling::Accounts::User::staff)
        allSessions = Sessions::getStaffSessions(currentUser->id());
    else if (currentUser->userType() == Timetabling::Accounts::User::admin)
        allSessions = Sessions::getSessions();
    else
    {
        // Somehow not a student / staff / admin user
        lastErrMsg = "Unsuitable Account for retrieving timetable information";
        return CMD_FAIL;
    }

    // Construct new timetable using all sessions and revert to current academic week + year
    timetable = Timetable::Timetable(allSessions);
    timetable.loadWeeklySessions();

    return CMD_OK;
}

cmdResult ConsoleApplication::ttblView(const Args &_args)
{
    Sessions::Sessions sessions = timetable.getWeekSessions();

    auto wkStart = timetable.getWeekStart();
    printf("Timetable for week Beginning: %s\n", Time::getLongDateString(wkStart.date()).c_str());

    // order by startTime
    std::sort(sessions.begin(), sessions.end(), [](Sessions::Session& _sessA, Sessions::Session& _sessB){
        return _sessA.startTime() < _sessB.startTime();
    });

    // Split into occured sessions and future sessions
    Sessions::Sessions occuredSessions, futureSessions;
    std::for_each(sessions.begin(), sessions.end(), [&](Sessions::Session& _session){
       bool occured = Sessions::sessionOccured(_session.id());

        (occured ? occuredSessions : futureSessions).push_back(_session);
    });

    using Accounts::User;
    printf("|\tPrevious Sessions\t|");
    for (auto& session : occuredSessions)
    {
        std::string sessIDStr = currentUser->userType() == User::admin ? formatStr("SessionID: {}", session.id()) : "";
        printf("\n|\n%s\n%s", sessIDStr.c_str(), session.getString().c_str());
    }

    printf("\n|\tUpcoming Sessions\t|");
    for (auto& session : futureSessions)
    {
        std::string sessIDStr = currentUser->userType() == User::admin ? formatStr("SessionID: {}", session.id()) : "";
        printf("\n|\n%s\n%s", sessIDStr.c_str(), session.getString().c_str());
    }

    return CMD_OK;
}

cmdResult ConsoleApplication::ttblFilter(const Args &_args)
{
    if (hasArgument(_args, "mode", 0) != CMD_OK) return CMD_FAIL;
    std::string mode = _args[0];
    if (mode == "clear")
    {
        timetable.clearFilters();
        timetable.loadWeeklySessions();
        printf("Timetable Filters cleared");
        return CMD_OK;
    }
    else if (mode != "add")
    {
        lastErrMsg = "Argument mode must be either <clear> or <add>";
        return CMD_FAIL;
    }

    if (hasArgument(_args, "filterObj", 1) != CMD_OK) return CMD_FAIL;
    std::string filterObj = _args[1];

    if (hasArgument(_args, "filterID", 2) != CMD_OK) return CMD_FAIL;
    if (isNumerical(_args[2], "filterID") != CMD_OK) return CMD_FAIL;
    int id = std::stoi(_args[2]);

    Timetable::FilterFunc filterFunc;

    if (filterObj == "Module")
    {
        filterFunc = [&](Sessions::Session& _session){
            return _session.module()->id() == id;
        };
    }
    else if (filterObj == "Group")
    {
        filterFunc = [&](Sessions::Session& _session){
            return _session.group()->id() == id;
        };
    }
    else if (filterObj == "Room")
    {
        filterFunc = [&](Sessions::Session& _session){
            return _session.roomID() == id;
        };
    }
    else if (filterObj == "Staff")
    {
        filterFunc = [&](Sessions::Session& _session){
            return _session.staff()->id() == id;
        };
    }
    else
    {
        lastErrMsg = "Argument filterObj must be one of <Module>, <Group>, <Room> <Staff>";
        return CMD_FAIL;
    }

    timetable.addFilter(filterFunc);
    timetable.loadWeeklySessions();

    printf("New Filter for %s applied to timetable", filterObj.c_str());
    return CMD_OK;
}

cmdResult ConsoleApplication::ttblWeek(const Args &_args)
{
    int academicWeek = -1;
    int academicYear = -1;

    if (hasArgument(_args, "academicWeek", 0) == CMD_OK)
    {
        if (isNumerical(_args[0], "academicWeek") != CMD_OK || std::stoi(_args[0]) < 1)
        {
            lastErrMsg = "Academic Week input must be a positive integer";
            return CMD_FAIL;
        }
        else academicWeek = std::stoi(_args[0]);
    }
    else academicWeek = Time::getAcademicWeek(nullptr);

    if (hasArgument(_args, "academicYear", 1) == CMD_OK)
    {
        if (isNumerical(_args[1], "academicYear") != CMD_OK || std::stoi(_args[1]) < 2015)
        {
            lastErrMsg = "Academic Year input must be a positive integer over 2015";
            return CMD_FAIL;
        }
        else academicYear = std::stoi(_args[1]);
    }
    else academicYear = Time::getAcademicStart(nullptr).date().year();

    timetable.setWeek(academicWeek);
    timetable.setYear(academicYear);
    timetable.loadWeeklySessions();

    QDateTime weekStart = Time::getWeekStart(academicYear, academicWeek);
    std::string wkStart = Time::getDateTimeString(weekStart);

    printf("Timetable updated to Week Beginning: %s", wkStart.c_str());

    return CMD_OK;
}

void writeCSVLine(std::ofstream & _file, const Args& _fields, int _fieldMax = 7)
{
    for (int i = 0; i < _fieldMax; i++)
    {
        std::string field = (i >= _fields.size() ? "" : _fields[i]);
        _file << field << ",";
    }
    _file << std::endl;
}

cmdResult ConsoleApplication::ttblExport(const Args&)
{
    using Accounts::User;

    Sessions::Sessions sessions = timetable.getWeekSessions();

    bool student = currentUser->userType() == User::student;
    std::string idStr = student ? Accounts::Student(*currentUser).idStr() : Accounts::Staff(*currentUser).userName();
    std::string ttblUser = formatStr("Timetable for {}, {} {}", currentUser->accountOwner(),
                                     student ? "StudentID" : "StaffID", idStr);

    auto wkStart = timetable.getWeekStart();
    std::string acaWeekStr = formatStr("Academic Week: {}", Time::getAcademicWeek(&wkStart));
    std::string wkStartStr = formatStr("Week Beginning: {}", Time::getLongDateString(wkStart.date()));

    // order by startTime
    std::sort(sessions.begin(), sessions.end(), [](Sessions::Session& _sessA, Sessions::Session& _sessB){
        return _sessA.startTime() < _sessB.startTime();
    });

    // Create file
    std::string fName = formatStr("Ttbl_{}_{}.csv", idStr, Time::getDateString(wkStart.date()));
    std::ofstream file(fName);

    int cols = 7;
    std::vector<Sessions::Sessions> dailySessions {};
    Args wDays = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
    for (int d = 0; d < wDays.size(); d++)
    {
        Sessions::Sessions daySessions {};
        std::for_each(sessions.begin(), sessions.end(), [&](Sessions::Session& _session){
            if (_session.startTime().date().dayOfWeek() == d + 1)
            {
                daySessions.push_back(_session);
            }
        });

        dailySessions.push_back(daySessions);
        cols = std::max(cols, (int)daySessions.size());
    }

    // Write in header information
    writeCSVLine(file, {ttblUser}, cols);
    writeCSVLine(file, {acaWeekStr}, cols);
    writeCSVLine(file, {wkStartStr}, cols);
    writeCSVLine(file, {}, cols);

    for (int d = 0; d < wDays.size(); d++) {
        Args stringSessions {wDays[d]};

        auto& ds = dailySessions[d];
        for (auto& session : ds)
        {
            std::string sessionStr = session.getString();
            size_t nlPos = sessionStr.find('\n');
            sessionStr.replace(nlPos, 1, " ");

            stringSessions.push_back(sessionStr);
        }

        writeCSVLine(file, stringSessions, cols);
    }

    file.close();

    printf("Timetable %s Exported!", fName.c_str());
    return CMD_OK;
}