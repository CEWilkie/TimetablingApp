//
// Created by cew05 on 17/10/2024.
//

#ifndef TIMETABLINGAPP_TIMETABLEWIDGET_H
#define TIMETABLINGAPP_TIMETABLE_H

#include <ctime>

#include "BaseContainerWidget.h"
#include "../../../GraphicalUI/QInclude.h"
#include "../../../Timetabling/Lesson.h"

class TimetableWidget;

class TimetableSlot {
    private:
        std::unique_ptr<SQLiteInterface::Lesson> lesson  {};

        // ui members
        BaseWidget* base = new BaseWidget();
        QLabel* moduleLabel = new QLabel("MODULE_NAME_UNSET", base->get());
        QLabel* roomLabel = new QLabel("LOCATION_UNSET", base->get());

        friend class TimetableWidget;

    public:
        explicit TimetableSlot(const SQLiteInterface::Lesson& _lessonRecord);
        ~TimetableSlot();

        void AddToTimetableDisplay(TimetableWidget* _timetable);
        void RemoveFromTimetableDisplay(TimetableWidget* _timetable);
};



class TimetableWidget {
    private:
        // Lessons
        std::vector<std::unique_ptr<SQLiteInterface::Lesson>> weekLessons {};
        std::vector<std::unique_ptr<TimetableSlot>> weekTimetabledLessons {};

        // Timetable Display Week
        unsigned int week = 1;
        tm weekStart {0,0,0,1,8,124};

        // Timetable UI
        std::unique_ptr<BaseWidget> base = std::make_unique<BaseWidget>();
        QTableWidget* timetableCanvas = new QTableWidget(24, 7);
        QLabel* timetableWeek = new QLabel("Academic Week <WEEK>");
        QLabel* timetableWeekDate = new QLabel("Week beginning: <DAY> of <MONTH>");
        QPushButton* prevWeek = new QPushButton("<");
        QPushButton* nextWeek = new QPushButton(">");
        QPushButton* resetWeek = new QPushButton("Return to this week");
        QPushButton* exportTimetable = new QPushButton("Download Timetable");

        // Table Functionality
        void UpdateWeekLabels();
        void SetToCurrentWeek();

    public:
        explicit TimetableWidget(QWidget* _parentWidget);
        ~TimetableWidget();

        void DisplayLessons();
        void ResetScroll();

        void SetLessons(const std::vector<SQLiteInterface::Lesson>& _lessons);
        void CreateTimeslots();

        [[nodiscard]] BaseWidget* GetBaseWidget() const { return base.get(); };
        [[nodiscard]] QTableWidget* GetTimetable() const { return timetableCanvas; };
        [[nodiscard]] SQLiteInterface::Lesson* GetSelectedLesson() const;

        [[nodiscard]] static tm GetAcademicYearFor(tm& _date);

        friend class TimetableSlot;

    public slots:
        void IncrementWeek(int _inc);
};


#endif //TIMETABLINGAPP_TIMETABLEWIDGET_H
