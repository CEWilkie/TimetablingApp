//
// Created by cew05 on 21/11/2024.
//

#ifndef TIMETABLINGAPP_LESSON_H
#define TIMETABLINGAPP_LESSON_H

#include <array>

#include "Module.h"
#include "Group.h"
#include "../UserAccounts/Student.h"

class Lesson {
    public:
        typedef std::array<int, 2> duration; // hour mins
        typedef std::vector<Lesson> list;
        typedef std::pair<tm, duration> timeslot;

    private:
        // lesson info
        std::shared_ptr<Module> module;
        std::shared_ptr<Group> group;
        std::string room {"ISC005"};
        std::string type {"Laboratory"};
        tm startTime {};
        duration length {0,0};

    public:
        Lesson(const Module& _module, const Group& _group, const std::string &_room, const std::string &_type,
                      const std::string &_startDateTime, const duration &_duration);
        ~Lesson() = default;

        // Retrieve Lesson Info
        [[nodiscard]] Module*  GetModule() const { return module.get(); }
        [[nodiscard]] Group* GetGroup() const { return group.get(); }
        [[nodiscard]] std::string GetRoom() const { return room; }
        [[nodiscard]] std::string GetType() const { return type; }
        [[nodiscard]] timeslot GetTimeslot() const { return {startTime, length}; }

        // Manage Lessons
        static bool CreateLesson(const Lesson& _lesson);
        static bool DeleteLesson(int _id);
        static bool UpdateLesson(int _id, const std::string& _newName, Staff* _newLeader);
        static list FetchLessons(Group* _searchGroup, Module* _searchModule, Student* _searchStudent, Staff* _searchStaff, int _maxReturn = 100);
};


#endif //TIMETABLINGAPP_LESSON_H
