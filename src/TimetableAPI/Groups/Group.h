//
// Created by cew05 on 08/04/2025.
//

#ifndef TIMETABLINGAPP_GROUP_H
#define TIMETABLINGAPP_GROUP_H

#include "TimetableAPI.h"

namespace Timetabling::Groups {
    class Group : public ModifiableRecord {
        public:
            Group();
            explicit Group(const ModifiableRecord& _record);
            explicit Group(const Record& _record);

            bool setName(const std::string& _name);

            int id();
            std::string name();
    };
}

#endif //TIMETABLINGAPP_GROUP_H
