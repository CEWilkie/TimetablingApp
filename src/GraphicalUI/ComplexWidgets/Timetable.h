//
// Created by cew05 on 17/10/2024.
//

#ifndef TIMETABLINGAPP_TIMETABLE_H
#define TIMETABLINGAPP_TIMETABLE_H

#include <ctime>

#include "BaseContainerWidget.h"
#include "../QInclude.h"
#include "../../Timetabling/Lesson.h"

class Timetable;

class TimetableSlot {
    private:
        std::unique_ptr<SQLiteInterface::Lesson> lesson  {};

        // ui members
        BaseWidget* base = new BaseWidget();
        QLabel* moduleLabel = new QLabel("MODULE_NAME_UNSET", base->get());
        QLabel* roomLabel = new QLabel("LOCATION_UNSET", base->get());

    public:
        explicit TimetableSlot(const SQLiteInterface::Lesson& _lessonRecord);
        ~TimetableSlot();

        void AddToTimetableDisplay(Timetable* _timetable);
        void RemoveFromTimetableDisplay(Timetable* _timetable);
};



class Timetable {
    private:
        // Lessons
        std::vector<std::unique_ptr<SQLiteInterface::Lesson>> weekLessons {};
        std::vector<std::unique_ptr<TimetableSlot>> weekTimetabledLessons {};

        // Timetable Display Week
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

        // Table Functionality
        void UpdateWeekLabels();
        void SetToCurrentWeek();

    public:
        explicit Timetable(QWidget* _parentWidget);
        ~Timetable();

        void DisplayLessons();
        void ResetScroll();

        void SetLessons(const std::vector<SQLiteInterface::Lesson>& _lessons);
        void CreateTimeslots();

        [[nodiscard]] QWidget* GetBaseWidget() const { return timetableBase.get(); };
        [[nodiscard]] QTableWidget* GetTimetable() const { return timetableCanvas; };

        friend class TimetableSlot;

    public slots:
        void IncrementWeek(int _inc);
};


#endif //TIMETABLINGAPP_TIMETABLE_H
