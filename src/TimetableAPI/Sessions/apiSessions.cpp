//
// Created by cew05 on 07/04/2025.
//

#include "../TimetableAPI.h"

using namespace Timetabling;

RecordPtr Sessions::createSessionType(const std::string &_name)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Create new Session Type
    int res = c.executeChecked(formatStr("insert into {} (name) values (?)", tblSessionType), {_name});
    if (res != SQLITE_OK) return nullptr;

    // Get Session Type
    return getSessionType(_name);
}

RecordPtr Sessions::removeSessionType(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Get Session Type from id
    RecordPtr sessionType = getSessionType(_id);
    if (sessionType == nullptr) return nullptr;

    int res = c.executeChecked(formatStr("delete from {} where id = {}", tblSessionType, _id));
    if (res != SQLITE_OK) return nullptr;

    // Get Session Type
    return sessionType;
}

RecordPtr Sessions::getSessionType(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {} where id = {}", tblSessionType, _id));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    return std::make_unique<Record>(c.getRecords()[0]);
}

RecordPtr Sessions::getSessionType(const std::string &_name)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {} where name = ?", tblSessionType), {_name});
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    return std::make_unique<Record>(c.getRecords()[0]);
}

Records Sessions::getSessionTypes()
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {}", tblSessionType));
    if (res != SQLITE_OK) return {};

    return c.getRecords();
}

Sessions::RoomPtr Sessions::createRoom(const std::string &_buildingName, int _roomNo, int _capacity)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    std::string sql = "insert into {} (building, room, capacity) values (?, {}, {})";
    int res = c.executeChecked(formatStr(sql, tblRoom, _roomNo, _capacity), {_buildingName});
    if (res != SQLITE_OK) return nullptr;

    return getRoom(_buildingName, _roomNo);
}

Sessions::RoomPtr Sessions::removeRoom(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    RoomPtr room = getRoom(_id);
    if (room == nullptr) return nullptr;

    int res = c.executeChecked(formatStr("delete from {} where id = {}", tblRoom, _id));
    if (res != SQLITE_OK) return nullptr;

    return room;
}

Sessions::RoomPtr Sessions::getRoom(const std::string &_buildingName, int _roomNo)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    std::string sql = "select * from {} where building = ? and room = {}";
    int res = c.executeChecked(formatStr(sql, tblRoom, _roomNo), {_buildingName});
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    return std::make_unique<Room>(c.getRecords()[0]);
}

Sessions::RoomPtr Sessions::getRoom(int _id)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {} where id = {}", tblRoom, _id));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    return std::make_unique<Room>(c.getRecords()[0]);
}

std::vector<Sessions::Room> Sessions::getRooms()
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {}", tblRoom));
    if (res != SQLITE_OK) return {};

    auto rooms = Room::makeRecords<Room>(c.getRecords());
    return rooms;
}

Sessions::SessionPtr Sessions::createSession(int _moduleID, int _groupID, int _staffID, int _type, int _roomID,
                                             QDateTime _startTime, QTime _duration)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READWRITE);

    // Convert from QTime to string
    std::string startTimeStr = Time::getDateTimeString(_startTime);
    std::string durationStr = Time::getTimeString(_duration);

    // Create new session
    std::string sql = "insert into {} (groupID, moduleID, staffID, type, roomID, startTime, duration) "
                      "values ({}, {}, {}, {}, {}, ?, ?)";
    sql = formatStr(sql, tblSession, _groupID, _moduleID, _staffID, (int)_type, _roomID);
    int res = c.executeChecked(sql, {startTimeStr, durationStr});
    if (res != SQLITE_OK) return nullptr;

    // Create attendance for session

    // Retrieve last created session using seq value
    res = c.executeChecked(formatStr("select seq from sqlite_sequence where name = '{}'", tblSession));
    if (res != SQLITE_OK || c.getRecords().empty()) return nullptr;

    // Fetch session record using seq as id
    int id = std::stoi(c.getRecords()[0].Get("seq"));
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
    return Session::makeRecords<Session>(records);
}

Sessions::Sessions Sessions::getGroupSessions(int _groupID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {} where groupID = {}", tblSession, _groupID));
    if (res != SQLITE_OK) return {};

    // Create Sessions from Records
    Records records = c.getRecords();
    return Session::makeRecords<Session>(records);
}

Sessions::Sessions Sessions::getStudentSessions(int _studentID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    std::string sql = "select * from {} where groupID in (select groupID from {} where studentID = {})";
    int res = c.executeChecked(formatStr(sql, tblSession, tblStudentLinkGroup, _studentID));
    if (res != SQLITE_OK) return {};

    // Create Sessions from Records
    Records records = c.getRecords();
    return Session::makeRecords<Session>(records);
}

Sessions::Sessions Sessions::getStaffSessions(int _staffID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {} where staffID = {}", tblSession, _staffID));
    if (res != SQLITE_OK) return {};

    // Create Sessions from Records
    Records records = c.getRecords();
    return Session::makeRecords<Session>(records);
}

Sessions::Sessions Sessions::getRoomSessions(int _roomID)
{
    Connection c = Connection(dataBase, SQLITE_OPEN_READONLY);

    int res = c.executeChecked(formatStr("select * from {} where roomID = {}", tblSession, _roomID));
    if (res != SQLITE_OK) return {};

    // Create Sessions from Records
    Records records = c.getRecords();
    return Session::makeRecords<Session>(records);
}

bool Sessions::sessionOccured(int _id)
{
    SessionPtr session = getSession(_id);

    // Amount of times Midnight hit between Start and End -> Days
    QDateTime sessionStart = session->startTime();
    QDateTime now = Time::makeSafeDate(nullptr);
    return sessionStart.daysTo(now) > 0;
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

