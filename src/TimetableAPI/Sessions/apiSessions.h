//
// Created by cew05 on 07/04/2025.
//

#ifndef TIMETABLINGAPP_APISESSIONS_H
#define TIMETABLINGAPP_APISESSIONS_H

#include <QTime>
#include <QDateTime>

namespace Timetabling::Sessions {
    using namespace SQLiteInterface;

    class Session;
    typedef std::vector<Session> Sessions;
    typedef std::unique_ptr<Session> SessionPtr;

    RecordPtr createSessionType(const std::string& _name);
    RecordPtr removeSessionType(int _id);
    RecordPtr getSessionType(int _id);
    RecordPtr getSessionType(const std::string& _name);
    enum Attended {
        notOccured = 'N', unauthAbsent = 'U', authAbsent = 'A', present = 'P'
    };

    // Session retrieval / Creation
    SessionPtr createSession(int _moduleID, int _groupID, int _staffID, int _type, int _roomID,
                             QDateTime _startTime, QTime _duration);
    SessionPtr removeSession(int _id);
    SessionPtr getSession(int _id);
    Sessions getSessions();

    Sessions getGroupSessions(int _groupID);
    Sessions getStudentSessions(int _studentID);
    Sessions getStaffSessions(int _staffID);
    Sessions getRoomSessions(int _roomID);

    bool sessionOccured(int _id);
    void setAttendance(int _studentID, int _sessionID, char _attendance);
    void markStudentAttendance(const std::vector<int>& _studentIDs, int _sessionID, char _attendance);
    void setGroupAttendance(int _groupID, int _sessionID, char _attendance);
}

#endif //TIMETABLINGAPP_APISESSIONS_H
