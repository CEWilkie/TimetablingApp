//
// Created by cew05 on 22/10/2024.
//

#ifndef TIMETABLINGAPP_STATUSTABLE_H
#define TIMETABLINGAPP_STATUSTABLE_H

#include "BaseContainerWidget.h"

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
        BaseWidget* base = new BaseWidget();
        QLabel* label = new QLabel("Status Table", base->get());
        QTableWidget* table = new QTableWidget(10, 1, base->get());

        StatusList statusList {};
        std::function<StatusList()> fetchStatusFunction {};

    public:
        StatusTable(const std::string& _label, std::function<StatusList()> _fsFunc);
        ~StatusTable() = default;

        void PopulateTable();

        [[nodiscard]] QWidget* GetBaseWidget() const { return base->get(); }

};

#endif //TIMETABLINGAPP_STATUSTABLE_H
