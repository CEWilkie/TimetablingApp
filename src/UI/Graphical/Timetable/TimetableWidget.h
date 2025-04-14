//
// Created by cew05 on 09/04/2025.
//

#ifndef TIMETABLINGAPP_TIMETABLEWIDGET_H
#define TIMETABLINGAPP_TIMETABLEWIDGET_H

#include "TimetableAPI.h"

#include "../ComplexWidgets/BaseContainerWidget.h"

#include <QTableWidget>
#include <QPushButton>

struct SessionWidget {
    SessionWidget(Timetabling::Sessions::Session _session);

    Timetabling::Sessions::Session session;
    std::unique_ptr<BaseWidget> base;
    QLabel* moduleLabel = new QLabel();
    QLabel* roomLabel = new QLabel();
};

class TimetableWidget : public Timetabling::Timetable::Timetable {
    public:
        explicit TimetableWidget(QWidget* _parent);
        ~TimetableWidget();

        // Session display
        void setSessions(Timetabling::Sessions::Sessions& _sessions);
        void updateWeekDisplay();
        void updateWeekLabels();
        void setToCurrentWeek();

        // Other functionality
        void resetScroll();

        [[nodiscard]] Timetabling::Sessions::Session* getSelectedLesson();
        [[nodiscard]] BaseWidget* getBase() { return base.get(); }
        [[nodiscard]] QTableWidget* getTable() { return timetableCanvas; }
    private:
        // Adding sessions to timetable
        void displaySession(Timetabling::Sessions::Session& _session);
        void clearTimetable();

        std::vector<SessionWidget> sessionWidgets;

        // Timetable UI
        std::unique_ptr<BaseWidget> base = std::make_unique<BaseWidget>();
        QTableWidget* timetableCanvas = new QTableWidget(24, 7);
        QLabel* timetableWeek = new QLabel("Academic Week <WEEK>");
        QLabel* timetableWeekDate = new QLabel("Week beginning: <DAY> of <MONTH>");
        QPushButton* prevWeek = new QPushButton("<");
        QPushButton* nextWeek = new QPushButton(">");
        QPushButton* resetWeek = new QPushButton("Return to this week");
        QPushButton* exportTimetable = new QPushButton("Download Timetable");
};


#endif //TIMETABLINGAPP_TIMETABLEWIDGET_H
