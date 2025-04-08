//
// Created by cew05 on 08/04/2025.
//

#ifndef TIMETABLINGAPP_MODULE_H
#define TIMETABLINGAPP_MODULE_H

#include "TimetableAPI.h"

namespace Timetabling::Modules {
    class Module : public ModifiableRecord {
        public:
            Module();
            explicit Module(const ModifiableRecord& _record);
            explicit Module(const Record& _record);

            bool setName(const std::string& _name);

            int id();
            std::string name();
    };
}



#endif //TIMETABLINGAPP_MODULE_H
