//
// Created by cew05 on 04/12/2024.
//

#ifndef TIMETABLINGAPP_LESSON_H
#define TIMETABLINGAPP_LESSON_H

#include "../../sqlite3/SQLiteInterface.h"

namespace SQLiteInterface {
    class Lesson : public ModifiableRecord {
        public:
            typedef std::array<int, 2> duration;

            Lesson() : ModifiableRecord() {};
            explicit Lesson(const Record& _record) : ModifiableRecord(LESSONS, _record) {
                // Fetch moduleID, groupID from moduleGroup
                Table::fieldNames fields {"moduleID", "groupID"};
                Table::fields search {{"id", Types::exact}};
                Record moduleGroup = MODULEGROUPS.Fetch(fields, search, {Get("moduleGroupID")})[0];

                // Fetch Module
                fields = {"id", "name", "moduleLeaderID"};
                search = {{"id", Types::exact}};
                module = MODULES.Fetch(fields, search, {moduleGroup.Get("moduleID")})[0];

                // Fetch Group
                fields = {"id", "groupName"};
                search = {{"id", Types::exact}};
                group = GROUPS.Fetch(fields, search, {moduleGroup.Get("groupID")})[0];
            }

            // Fetch Timeslot info
            [[nodiscard]] tm GetStartTime() const {
                tm startTime {};

                // parse time string
                std::istringstream dateStream(Get("startTime"));
                dateStream >> std::get_time(&startTime, "%d-%m-%Y %H:%M");

                return startTime;
            }

            [[nodiscard]] duration GetDuration() const {
                tm duration {};

                // parse time string
                std::istringstream dateStream(Get("duration"));
                dateStream >> std::get_time(&duration, "%H:%M");

                return {duration.tm_hour, duration.tm_min};
            }

            // Fetch Module Group
            [[nodiscard]] Record GetModule() const { return module; }
            [[nodiscard]] Record GetGroup() const { return group; }

        private:
            Record module = Record();
            Record group = Record();
    };
}

#endif //TIMETABLINGAPP_LESSON_H
