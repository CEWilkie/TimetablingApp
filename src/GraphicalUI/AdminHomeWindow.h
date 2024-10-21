//
// Created by cew05 on 17/10/2024.
//

#ifndef TIMETABLINGAPP_ADMINHOMEWINDOW_H
#define TIMETABLINGAPP_ADMINHOMEWINDOW_H

#include <QLabel>
#include <QTableWidget>
#include <QHeaderView>
#include <QLineEdit>

#include <functional>

#include "BasicWindow.h"


// shove all this somewhere else later
class Status {
    private:
        std::unique_ptr<QWidget> statusBase = std::make_unique<QWidget>();
        QGridLayout* statusLayout = new QGridLayout(statusBase.get());
        QLabel* statusName = new QLabel("<STATUS NAME>", statusBase.get());
        QLabel* actionLabel = new QLabel("No actions required", statusBase.get());
        QLabel* actionIcon = new QLabel(statusBase.get());

    public:
        explicit Status(const std::string& _l);

        [[nodiscard]] QWidget* GetBaseWidget() const { return statusBase.get(); };
};
typedef std::vector<std::unique_ptr<Status>> StatusList;

class StatusTable {
    private:
        std::unique_ptr<QWidget> tableBase = std::make_unique<QWidget>();
        QGridLayout* baseLayout = new QGridLayout(tableBase.get());
        QLabel* label = new QLabel("Status Table", tableBase.get());
        QTableWidget* table = new QTableWidget(10, 1, tableBase.get());

        StatusList statusList {};
        std::function<StatusList()> fetchStatusFunction {};

    public:
        StatusTable(const std::string& _label, std::function<StatusList()> _fsFunc);
        ~StatusTable() = default;

        void PopulateTable();

        [[nodiscard]] QWidget* GetBaseWidget() const { return tableBase.get(); }

};




/*
 * Add, edit, and delete modules.
2. Add, edit, and delete student groups.
3. Define and manage types of sessions (e.g., lectures, labs).
4. Register students and assign them to groups.
5. Register lecturers and assign them to modules and sessions.
6. Add, edit, and delete rooms (lecture halls, labs, etc.).
7. Create and update timetables by week number for each academic year (Week 1 to Week 53).
8. Search for timetable conflicts (Advanced Feature
 */

class AdminHomeWindow : public BasicWindow {
    private:
        // windows
        QLabel* welcomeLabel = new QLabel("System Status Overview", cwHomepage);
        QWidget* cwModulesPage = new QWidget(centralWidget);
        QWidget* cwGroupsPage = new QWidget(centralWidget);
        QWidget* cwConflictsPage = new QWidget(centralWidget);

        // Tables
        StatusTable* modulesTable = new StatusTable("Student Modules", [this] { return PopulateStudentModules(); });
        StatusTable* groupsTable = new StatusTable("Student Groups", [this] { return PopulateStudentGroups(); });
        StatusTable* conflictsTable = new StatusTable("Timetable Conflicts", [this] { return SearchForTimetableConflicts(); });

        // Modules Page
        QGridLayout* modulesPageLayout = new QGridLayout(cwModulesPage);
        QLineEdit* moduleName = new QLineEdit(cwModulesPage);
        QPushButton* createModule = new QPushButton("Create Module", cwModulesPage);

        // Student Groups View
        QGridLayout* groupsPageLayout = new QGridLayout(cwGroupsPage);

        // Timetable Conflicts View
        QGridLayout* conflictsPageLayout = new QGridLayout(cwConflictsPage);

        // Functions to populate the homepage lists
        StatusList PopulateStudentModules();
        StatusList PopulateStudentGroups();
        StatusList SearchForTimetableConflicts();

        // Functions to change the centralWidget to their respective view
        void Homepage() override;
        void ViewModules();
        void ViewGroups();
        void ViewConflicts();

    public:
        AdminHomeWindow();

};


#endif //TIMETABLINGAPP_ADMINHOMEWINDOW_H
