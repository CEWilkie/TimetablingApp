//
// Created by cew05 on 08/04/2025.
//

#include "Session.h"

#include <algorithm>

using namespace Timetabling::Sessions;

Session::Session(const SQLiteInterface::Record &_record) : ModifiableRecord(
        _record, tblSession, dataBase)
{}

Session::Session(const SQLiteInterface::ModifiableRecord &_record) : ModifiableRecord(_record)
{}

Session::~Session() = default;

Sessions Session::makeSessions(SQLiteInterface::Records& _records)
{
    Sessions sessions;
    std::transform(_records.begin(), _records.end(), sessions.begin(), [](Record& r){
        return Session(r);
    });

    return sessions;
}

bool Session::setStaff(int _id)
{
    return Set("staffID", std::to_string(_id));
}

bool Session::setRoom(int _id)
{
    return Set("roomID", std::to_string(_id));
}

bool Session::setStartTime(const QDateTime& _dateTime)
{
    std::string timeStr = Time::getTimeString(_dateTime);
    return Set("startTime", timeStr);
}

bool Session::setDuration(const QTime& _time)
{
    std::string durStr = Time::getDurationStr(_time);
    return Set("duration", durStr);
}

int Session::getIntValue(const std::string &_field)
{
    std::string valStr = Get(_field);
    if (valStr.empty()) return -1;

    try{
        return std::stoi(valStr);
    }
    catch (std::invalid_argument& ia)
    {
        return -1;
    }
}

int Session::id()
{
    return getIntValue("id");
}

int Session::groupID()
{
     return getIntValue("groupID");
}

int Session::moduleID()
{
    return getIntValue("moduleID");
}

int Session::staffID()
{
    return getIntValue("staffID");
}

int Session::roomID()
{
    return getIntValue("roomID");
}

Type Session::type()
{
    return (Type) getIntValue("type");
}

QDateTime Session::startTime()
{
    std::string timeStr = Get("startTime");
    return Time::getDateTime(timeStr);
}

QTime Session::duration()
{
    std::string durStr = Get("duration");
    return Time::getDuration(durStr);
}