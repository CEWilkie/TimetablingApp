//
// Created by cew05 on 07/04/2025.
//

#ifndef TIMETABLINGAPP_APISESSIONS_H
#define TIMETABLINGAPP_APISESSIONS_H

#include <QTime>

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

    std::string getTimeString(const tm& _someDate);
}

namespace Timetabling::Sessions {
    using namespace SQLiteInterface;

    enum Type {
        laboratory, seminar, groupMeeting, onlineMeeting, tutorial, lecture
    };
    std::string getSessionType(Type _type);

    // Session retrieval / Creation
    ModifiableRecordPtr createSession(int _moduleID, int _groupID, int _staffID, Type _type, int _roomID,
                                      tm *_startTime, QTime _duration);
    RecordPtr removeSession(int _id);
    RecordPtr getSession(int _id);
    Records getSessions();
    ModifiableRecordPtr getModifiable(const RecordPtr& _record);

    Records getGroupSessions(int _groupID);
    Records getStudentSessions(int _studentID);
    Records getStaffSessions(int _staffID);
    Records getRoomSessions(int _roomID);
}

#endif //TIMETABLINGAPP_APISESSIONS_H
