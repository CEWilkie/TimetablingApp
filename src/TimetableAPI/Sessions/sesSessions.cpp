//
// Created by cew05 on 07/04/2025.
//

#include "../TimetableAPI.h"
#include "apiSessions.h"
#include "Session.h"

#include <unordered_map>
#include <QTime>

using namespace Timetabling;

using enum Sessions::Type;
std::unordered_map<Sessions::Type, std::string> sessionTypeMap = std::unordered_map<Sessions::Type, std::string>(
        {{laboratory, "Laboratory"}, {seminar, "Seminar"}, {groupMeeting, "Group Meeting"},
        {onlineMeeting, "Virtual Meeting"}, {lecture, "Lecture"}, {tutorial, "Tutorial"}});

std::string Sessions::getSessionType(Timetabling::Sessions::Type _type)
{
    if (sessionTypeMap.count(_type) == 0)
        return "";
    else
        return sessionTypeMap.at(_type);
}

Sessions::SessionPtr Sessions::createSession(int _moduleID, int _groupID, int _staffID, Type _type, int _roomID,
                                             QDateTime _startTime, QTime _duration)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Convert from QTime to string
    std::string startTimeStr = Time::getTimeString(_startTime);
    std::string durationStr = Time::getDurationStr(_duration);

    // Create new session
    std::string sql = "insert into {} (groupID, moduleID, staffID, type, roomID, startTime, duration) "
                      "values ({}, {}, {}, {}, {}, ?, ?)";
    sql = formatStr(sql, tblSession, _moduleID, _groupID, _staffID, (int)_type, _roomID);
    int res = c.executeChecked(sql, {startTimeStr, durationStr});
    if (res != SQLITE_OK) return nullptr;

    // Create attendance for session

    // Retrieve last created session using seq value
    res = c.executeChecked(formatStr("select seq from sqlite_sequence where name = {}", tblSession));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    // Fetch session record using seq as id
    int id = std::stoi(c.getRecords()[0].Get("id"));
    return getSession(id);
}

Sessions::SessionPtr Sessions::removeSession(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Retrieve Session Record
    SessionPtr session = getSession(_id);
    if (session == nullptr) return nullptr;

    // Remove the Session
    int res = c.executeChecked(formatStr("delete from {} where id = {}", tblSession, _id));
    if (res != SQLITE_OK) return nullptr;

    return session;
}

Sessions::SessionPtr Sessions::getSession(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {} where id = {}", tblSession, _id));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    return std::make_unique<Session>(c.getRecords()[0]);
}

Sessions::Sessions Sessions::getSessions()
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {}", tblSession));
    if (res != SQLITE_OK) return {};

    // Create Sessions from Records
    Records records = c.getRecords();
    return Session::makeSessions(records);
}

Sessions::Sessions Sessions::getGroupSessions(int _groupID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {} where groupID = {}", tblSession, _groupID));
    if (res != SQLITE_OK) return {};

    // Create Sessions from Records
    Records records = c.getRecords();
    return Session::makeSessions(records);
}

Sessions::Sessions Sessions::getStudentSessions(int _studentID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    std::string sql = "select * from {} where groupID in (select groupID from {} where studentID = {})";
    int res = c.executeChecked(formatStr(sql, tblSession, tblStudentLinkGroup, _studentID));
    if (res != SQLITE_OK) return {};

    // Create Sessions from Records
    Records records = c.getRecords();
    return Session::makeSessions(records);
}

Sessions::Sessions Sessions::getStaffSessions(int _staffID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {} where staffID = {}", tblSession, _staffID));
    if (res != SQLITE_OK) return {};

    // Create Sessions from Records
    Records records = c.getRecords();
    return Session::makeSessions(records);
}

Sessions::Sessions Sessions::getRoomSessions(int _roomID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {} where roomID = {}", tblSession, _roomID));
    if (res != SQLITE_OK) return {};

    // Create Sessions from Records
    Records records = c.getRecords();
    return Session::makeSessions(records);
}

bool Sessions::sessionOccured(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    SessionPtr session = getSession(_id);
    QDateTime QstartTime = session->startTime();
    time_t startTime_t = (time_t)QstartTime.toSecsSinceEpoch();
    tm startTime = *localtime(&startTime_t);

    // Check if it is the next day
    tm sessionStartDay = Time::normaliseDate(&startTime);
    tm today = Time::normaliseDate(nullptr);
    return (mktime(&sessionStartDay) < mktime(&today));
}

void Sessions::setAttendance(int _studentID, int _sessionID, char _attendance)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // if the session has occured, mark as absent by default. Else use provided
    char attendance = sessionOccured(_sessionID) ? 'U' : _attendance;

    // Insert or Update used to ensure a record of attendance exists
    std::string sql = "insert into {} values ({}, {}, {}) on conflict do update set attendance = excluded.attendance";
    c.executeChecked(formatStr(sql, tblAttendance, _studentID, _sessionID, attendance));
}

void Sessions::setGroupAttendance(int _groupID, int _sessionID, char _attendance)
{
    std::vector<Accounts::Student> students = Groups::getGroupStudents(_groupID);
    std::vector<int> studentIDs {};
    std::transform(students.begin(), students.end(), studentIDs.begin(), [&](auto& student){
        return student.id();
    });

    markStudentAttendance(studentIDs, _sessionID, _attendance);
}

void Sessions::markStudentAttendance(const std::vector<int>& _studentIDs, int _sessionID, char _attendance)
{
    for (int id : _studentIDs) {
        setAttendance(id, _sessionID, _attendance);
    }
}

