//
// Created by cew05 on 08/04/2025.
//

#include "Session.h"

using namespace Timetabling::Sessions;

Session::Session() = default;

Session::Session(const SQLiteInterface::Record &_record) : ModifiableRecord(
        _record, tblSession, dataBase)
{}

Session::Session(const SQLiteInterface::ModifiableRecord &_record) : ModifiableRecord(_record)
{}

Session::~Session() = default;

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
    std::string timeStr = Time::getDateTimeString(_dateTime);
    return Set("startTime", timeStr);
}

bool Session::setDuration(const QTime& _time)
{
    std::string durStr = Time::getTimeString(_time);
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

Timetabling::Groups::GroupPtr Session::group()
{
    return Groups::getGroup(getIntValue("groupID"));
}

Timetabling::Modules::ModulePtr Session::module()
{
    return Modules::getModule(getIntValue("moduleID"));
}

Timetabling::Accounts::StaffPtr Session::staff()
{
    return Accounts::getStaff(getIntValue("staffID"));
}

int Session::roomID()
{
    return getIntValue("roomID");
}

int Session::type()//
{
    return getIntValue("type");
}

QDateTime Session::startTime()
{
    std::string timeStr = Get("startTime");
    return Time::getDateTime(timeStr);
}

QTime Session::duration()
{
    std::string durStr = Get("duration");
    return Time::getTime(durStr);
}

std::string Session::getString()
{
    // Get Start-End time
    QTime end = startTime().time().addMSecs(duration().msecsSinceStartOfDay());
    std::string startStr = Time::getDateTimeString(startTime());
    std::string endStr = Time::getTimeString(end);

    // Session Type
    RecordPtr sessionType = getSessionType(type());
    std::string type = sessionType->Get("name");

    // Other info
    std::string moduleName = module()->name();
    std::string staffName = staff()->accountOwner();
    std::string groupName = group()->name();
    std::string roomName = getRoom(roomID())->roomStr();

    return formatStr("{} to {}: {}\n{} in {} with {}. Group: {}",startStr, endStr, roomName,type,
                     moduleName,staffName,groupName);
}