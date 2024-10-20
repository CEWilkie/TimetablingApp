//
// Created by cew05 on 17/10/2024.
//

#ifndef TIMETABLINGAPP_TIMETABLE_H
#define TIMETABLINGAPP_TIMETABLE_H

#include <QTableWidget>
#include <QLabel>
#include <QGridLayout>
#include <QPushButton>
#include <ctime>

#include "../Timetabling/Module.h"
#include "../Timetabling/Group.h"

typedef std::array<int, 2> duration; // hour mins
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
        QLabel* moduleLabel = new QLabel("MODULE_NAME_UNSET", timeslotBase);
        QLabel* roomLabel = new QLabel("LOCATION_UNSET", timeslotBase);

    public:
        Lesson(Module *_module, Group *_group, const std::string &_room, const std::string &_type,
               const std::string &_startDate, const std::string &_startTime, const duration &_duration);
        ~Lesson();

        void AddToTimetableDisplay(Timetable* _timetable);
        void RemoveFromTimetableDisplay(Timetable* _timetable);
};



class Timetable {
    private:
        //
        std::vector<std::unique_ptr<Lesson>> weekLessons {};
        unsigned int week = 1;
        tm weekStart {0,0,0,1,8,124};

        // Timetable UI
        QWidget* timetableBase = new QWidget();
        QGridLayout* timetableLayout = new QGridLayout(timetableBase);
        QTableWidget* timetableCanvas = new QTableWidget(24, 7, timetableBase);
        QLabel* timetableWeek = new QLabel("Academic Week <WEEK>", timetableBase);
        QLabel* timetableWeekDate = new QLabel("Week beginning: <DAY> of <MONTH>", timetableBase);
        QPushButton* prevWeek = new QPushButton("<", timetableBase);
        QPushButton* nextWeek = new QPushButton(">", timetableBase);
        QPushButton* resetWeek = new QPushButton("Return to this week", timetableBase);

        //
        void UpdateWeekLabels();
        void SetToCurrentWeek();

    public:
        explicit Timetable(QWidget* _parentWidget);
        ~Timetable();
        void FetchLessons();
        void DisplayLessons();
        void ResetScroll();

        [[nodiscard]] QWidget* GetBaseWidget() const { return timetableBase; };
        [[nodiscard]] QTableWidget* GetTimetable() const { return timetableCanvas; };

        friend class Lesson;

    public slots:
        void IncrementWeek(int _inc);
};


#endif //TIMETABLINGAPP_TIMETABLE_H
