//
// Created by cew05 on 14/04/2025.
//

#ifndef TIMETABLINGAPP_ROOM_H
#define TIMETABLINGAPP_ROOM_H

#include "TimetableAPI.h"

namespace Timetabling::Sessions {
    class Room : public ModifiableRecord {
        public:
            Room();
            explicit Room(const Record& _record);
            explicit Room(const ModifiableRecord& _record);
            ~Room();

            // Retrieval
            std::string roomStr();
            int id();
            int roomNum();
            std::string building();
            int capacity();

        private:
            int getIntValue(const std::string& _field);
    };
}

#endif //TIMETABLINGAPP_ROOM_H
