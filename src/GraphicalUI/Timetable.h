//
// Created by cew05 on 17/10/2024.
//

#ifndef TIMETABLINGAPP_TIMETABLE_H
#define TIMETABLINGAPP_TIMETABLE_H

#include <QTableWidget>
#include <QLabel>
#include <QGridLayout>
#include <ctime>
#include <iomanip>

#include "../Timetabling/Module.h"
#include "../Timetabling/Group.h"

typedef std::array<int, 2> duration;
class Timetable;

class Lesson {
    private:
        // lesson info
        Module* module {};
        Group* group {};
        std::string room {"ISC005"};
        std::string type {"Laboratory"};
        tm startTime {};
        duration d {0,0};
        // Teacher/lecturer

        // ui members
        QWidget* timeslotBase = new QWidget();
        QGridLayout* timeslotLayout = new QGridLayout(timeslotBase);
        QLabel* moduleLabel = new QLabel("MODULE_NAME_UNSET");
        QLabel* teacherLabel = new QLabel("TEACHER_NAME_UNSET");
        QLabel* roomLabel = new QLabel("LOCATION_UNSET");
        QLabel* packingLabel = new QLabel();

    public:
        Lesson(Module *_module, Group *_group, const std::string &_room, const std::string &_type,
               const std::string &_startDate, const std::string &_startTime, const duration &_duration);
        ~Lesson();

        void AddToTimetableDisplay(Timetable* _timetable);
};



class Timetable {
    private:
        QTableWidget* timetableCanvas = new QTableWidget(24, 7, nullptr);
        std::vector<Lesson*> weekLessons {};

    public:
        explicit Timetable(QWidget* _parentWidget);
        void FetchLessons();
        void DisplayLessons();

        [[nodiscard]] QTableWidget* GetWidget() const { return timetableCanvas; };

        friend class Lesson;
};


#endif //TIMETABLINGAPP_TIMETABLE_H
