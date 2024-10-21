//
// Created by cew05 on 17/10/2024.
//

#ifndef TIMETABLINGAPP_TIMETABLE_H
#define TIMETABLINGAPP_TIMETABLE_H

#include <QTableWidget>
#include <QLabel>
#include <QGridLayout>
#include <QPushButton>
#include <QComboBox>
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
        std::unique_ptr<QWidget> timeslotBase = std::make_unique<QWidget>();
        QGridLayout* timeslotLayout = new QGridLayout(timeslotBase.get());
        QLabel* moduleLabel = new QLabel("MODULE_NAME_UNSET", timeslotBase.get());
        QLabel* roomLabel = new QLabel("LOCATION_UNSET", timeslotBase.get());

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
        std::unique_ptr<QWidget> timetableBase = std::make_unique<QWidget>();
        QGridLayout* timetableLayout = new QGridLayout(timetableBase.get());
        QTableWidget* timetableCanvas = new QTableWidget(24, 7, timetableBase.get());
        QLabel* timetableWeek = new QLabel("Academic Week <WEEK>", timetableBase.get());
        QLabel* timetableWeekDate = new QLabel("Week beginning: <DAY> of <MONTH>", timetableBase.get());
        QPushButton* prevWeek = new QPushButton("<", timetableBase.get());
        QPushButton* nextWeek = new QPushButton(">", timetableBase.get());
        QPushButton* resetWeek = new QPushButton("Return to this week", timetableBase.get());
        QPushButton* exportTimetable = new QPushButton("Download Timetable", timetableBase.get());
        QLabel* moduleSearchLabel = new QLabel("Show only for Module:", timetableBase.get());
        QComboBox* moduleSelect = new QComboBox(timetableBase.get());
        QLabel* teacherSearchLabel = new QLabel("Show only for Teacher:", timetableBase.get());
        QComboBox* teacherSelect = new QComboBox(timetableBase.get());

        // Table Functionality
        void UpdateWeekLabels();
        void SetToCurrentWeek();

    public:
        explicit Timetable(QWidget* _parentWidget);
        ~Timetable();
        void FetchLessons();
        void DisplayLessons();
        void ResetScroll();

        [[nodiscard]] QWidget* GetBaseWidget() const { return timetableBase.get(); };
        [[nodiscard]] QTableWidget* GetTimetable() const { return timetableCanvas; };

        friend class Lesson;

    public slots:
        void IncrementWeek(int _inc);
};


#endif //TIMETABLINGAPP_TIMETABLE_H
