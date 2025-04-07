//
// Created by cew05 on 07/04/2025.
//

#include "../TimetableAPI.h"

#include <unordered_map>
#include <QTime>

using namespace Timetabling;

const std::string tblSession = "Session";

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

ModifiableRecordPtr
Sessions::createSession(int _moduleID, int _groupID, int _staffID, Type _type, int _roomID, tm *_startTime,
                        QTime _duration)
{
//    Connection c = Connection();
}