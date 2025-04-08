//
// Created by cew05 on 07/04/2025.
//

#ifndef TIMETABLINGAPP_APISESSIONS_H
#define TIMETABLINGAPP_APISESSIONS_H

#include <QTime>
#include <QDateTime>

namespace Timetabling::Time {
    // defs
    static const time_t DAY_SECONDS = (60*60*24);

    // Time Comparisons
    double timeDifference(tm* _start, tm* _end);
    int daysDifference(tm* _start, tm* _end);
    bool withinDates(tm* _start, tm* _end, tm* _someDate);

    // Date normalisation and standardisation
    tm normaliseDate(const tm* _someDate);
    tm makeSafeDate(const tm* _someDate);

    // Academic Date Info
    tm getAcademicStart(const tm* _someDate);
    int getAcademicWeek(const tm* _someDate);
    tm getWeekStart(const tm* _someDate);
    tm getWeekStart(int _academicYearStart, int _academicWeek);

    // Time to String Conversions
    std::string getTimeString(const tm& _someDate);
    std::string getTimeString(const QDateTime& _someDate);
    std::string getDurationStr(const QTime& _someTime);

    // String to Time conversions
    QDateTime getDateTime(const std::string& _timeStr);
    QTime getDuration(const std::string& _timeStr);
}

namespace Timetabling::Sessions {
    using namespace SQLiteInterface;

    class Session;
    typedef std::vector<Session> Sessions;
    typedef std::unique_ptr<Session> SessionPtr;

    enum Type {
        laboratory, seminar, groupMeeting, onlineMeeting, tutorial, lecture
    };
    std::string getSessionType(Type _type);
    enum Attended {
        notOccured = 'N', unauthAbsent = 'U', authAbsent = 'A', present = 'P'
    };

    // Session retrieval / Creation
    SessionPtr createSession(int _moduleID, int _groupID, int _staffID, Type _type, int _roomID,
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
