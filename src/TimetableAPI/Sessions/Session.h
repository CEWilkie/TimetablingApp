//
// Created by cew05 on 08/04/2025.
//

#ifndef TIMETABLINGAPP_SESSION_H
#define TIMETABLINGAPP_SESSION_H

#include "TimetableAPI.h"

namespace Timetabling::Sessions {
    class Session : public ModifiableRecord {
        public:
            Session();
            explicit Session(const Record& _record);
            explicit Session(const ModifiableRecord& _record);
            ~Session();

            // Update values
            bool setStaff(int _id);
            bool setRoom(int _id);
            bool setStartTime(const QDateTime& _dateTime);
            bool setDuration(const QTime& _time);

            // Retrieval
            int id();
            Groups::GroupPtr group();
            Modules::ModulePtr module();
            Accounts::StaffPtr staff();
            int roomID();
            int type();
            QDateTime startTime();
            QTime duration();

            // Output
            std::string getString();

        private:
            int getIntValue(const std::string& _field);
    };
}


#endif //TIMETABLINGAPP_SESSION_H
