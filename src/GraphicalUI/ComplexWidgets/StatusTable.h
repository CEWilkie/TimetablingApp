//
// Created by cew05 on 22/10/2024.
//

#ifndef TIMETABLINGAPP_STATUSTABLE_H
#define TIMETABLINGAPP_STATUSTABLE_H

#include "BaseContainerWidget.h"

template<class S>
class Status {
    private:
        std::unique_ptr<S> statusObject;

        std::unique_ptr<BaseWidget> statusBase = std::make_unique<BaseWidget>(style::NONE);
        QLabel* statusName = new QLabel("<STATUS NAME>", statusBase->get());
        QLabel* actionLabel = new QLabel("No actions required", statusBase->get());
        QLabel* actionIcon = new QLabel(statusBase->get());

    public:
        explicit Status(S _statusObject, const std::string& _label) {
            statusObject = std::make_unique<S>(_statusObject);

            // Status UI setup
            statusBase->get()->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
            statusName->setText(_label.c_str());

            // add to layout
            statusBase->addWidget(statusName, 0, 0, 1, 2, Qt::AlignLeft);
            statusBase->addWidget(actionLabel, 1, 0, 1, 1, Qt::AlignLeft);
            statusBase->addWidget(actionIcon, 1, 1, 1, 1, Qt::AlignRight);

            statusName->setObjectName("ttSlotInfo");
            actionIcon->setObjectName("actionIcon");
            actionIcon->setFixedSize(15, 15);
        }

        [[nodiscard]] QWidget* GetBaseWidget() const { return statusBase->get(); };
        [[nodiscard]] QString GetLabel() const { return statusName->text(); };
        [[nodiscard]] S* GetObject() const { return statusObject.get(); };
};

template<class S>
using StatusList = std::vector<std::unique_ptr<Status<S>>>;



template<class S>
class StatusTable {
    private:
        std::unique_ptr<BaseWidget> base = std::make_unique<BaseWidget>(style::BASE);
        QLabel* label = new QLabel("Status Table", base->get());
        QTableWidget* table = new QTableWidget(10, 1, base->get());

        std::unique_ptr<BaseWidget> secondaryBase = std::make_unique<BaseWidget>(style::NONE);

        StatusList<S> statusList {};
        std::function<StatusList<S>()> fetchStatusFunction {};

    public:
        StatusTable(const std::string& _label, std::function<StatusList<S>()> _fsFunc) {
            label->setText(_label.c_str());
            fetchStatusFunction = std::move(_fsFunc);

            // set up table widget and layout
            base->addWidget(label, 0, 0, 1, 1);
            base->addWidget(table, 1, 0, 1, 1);
            base->addWidget(secondaryBase->get(), 2, 0, 1, 1);

            label->setObjectName("bannerLabel");
            label->setAlignment(Qt::AlignCenter);

            // set up table
            table->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Expanding);
            table->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
            table->setEditTriggers(QAbstractItemView::NoEditTriggers);
            table->setSelectionMode(QAbstractItemView::NoSelection);
            table->setHorizontalHeaderLabels({_label.c_str()});
            table->setColumnWidth(0, 200);
        }

        ~StatusTable() = default;

        void PopulateTable() {
            // remove prior data
            for (int row = 0; row < statusList.size(); row++) {
                table->setCellWidget(row, 0, nullptr);
            }
            statusList.clear();

            // retrieve status data
            statusList = fetchStatusFunction();

            // apply to table
            table->setRowCount(statusList.size());
            for (int row = 0; row < statusList.size(); row++) {
                table->setCellWidget(row, 0, statusList[row]->GetBaseWidget());
            }
        }

        [[nodiscard]] BaseWidget* GetBase() const { return base.get(); }
        [[nodiscard]] QWidget* GetBaseWidget() const { return base->get(); };
        [[nodiscard]] BaseWidget* GetSecondaryBase() const { return secondaryBase.get(); };
        [[nodiscard]] QTableWidget* GetTableWidget() const { return table; }
        [[nodiscard]] Status<S>* GetSelectedStatus() const {
            int row = table->currentRow();
            if (row >= statusList.size()) return nullptr;
            return statusList[row].get();
        }
};

#endif //TIMETABLINGAPP_STATUSTABLE_H
