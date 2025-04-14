//
// Created by cew05 on 22/10/2024.
//

#ifndef TIMETABLINGAPP_STATUSTABLE_H
#define TIMETABLINGAPP_STATUSTABLE_H

#include <memory>
#include <utility>

#include "BaseContainerWidget.h"

#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>


template<class S>
class Status {
    protected:
        std::unique_ptr<S> statusObject;

        std::unique_ptr<BaseWidget> statusBase = std::make_unique<BaseWidget>(style::NONE);
        QLabel* statusName = new QLabel("<STATUS NAME>", statusBase.get());
        QLabel* actionLabel = new QLabel("No actions required", statusBase.get());
        QLabel* actionIcon = new QLabel(statusBase.get());
        QPushButton* actionRemove = new QPushButton("X", statusBase.get());

        std::function<void(void*)> removeStatusFunction {};

    public:
        explicit Status(S _statusObject, const std::string& _label) {
            statusObject = std::make_unique<S>(_statusObject);

            // Status UI setup
            statusBase->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
            statusName->setText(_label.c_str());

            // add to layout
            statusBase->addWidget(statusName, 0, 0, 1, 1, Qt::AlignLeft);
            statusBase->addWidget(actionRemove, 0, 1, 1, 1, Qt::AlignRight);
            statusBase->addWidget(actionLabel, 1, 0, 1, 1, Qt::AlignLeft);
            statusBase->addWidget(actionIcon, 1, 1, 1, 1, Qt::AlignRight);

            statusName->setObjectName("ttSlotInfo");
            actionIcon->setObjectName("actionIcon");
            actionIcon->setFixedSize(15, 15);

            actionRemove->setFixedSize(15, 15);
        }

        void AssignFunction(const std::function<void(void*)>& _rsFunc) {
            if (_rsFunc == nullptr) return;

            removeStatusFunction = _rsFunc;
            QObject::connect(actionRemove, &QPushButton::clicked, [this]{ removeStatusFunction(static_cast<void*>(statusObject.get()));});
        }

        [[nodiscard]] QWidget* GetBaseWidget() const { return statusBase.get(); }
        [[nodiscard]] QPushButton* GetButton() const { return actionRemove; }
        [[nodiscard]] QString GetLabel() const { return statusName->text(); }
        [[nodiscard]] S* GetObject() const { return statusObject.get(); }
};

template<class S>
using StatusList = std::vector<std::unique_ptr<Status<S>>>;



template<class S>
class SmallStatus : public Status<S> {
    public:
        SmallStatus(S _statusObject, const std::string& _label) : Status<S>(_statusObject, _label) {
            // Status UI setup
            Status<S>::statusBase->get()->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
            Status<S>::statusBase->addWidget(Status<S>::statusName, 0, 0, 1, 2, Qt::AlignLeft);
            Status<S>::statusBase->addWidget(Status<S>::actionRemove, 0, 1, 1, 1, Qt::AlignLeft);

            Status<S>::statusName->setText(_label.c_str());
            Status<S>::statusName->setObjectName("ttSlotInfo");
        }
};




template<class S>
class StatusTable {
    private:
        style::StyleStruct style {style::BASE};
        std::unique_ptr<BaseWidget> base = std::make_unique<BaseWidget>(style::BASE);
        QLabel* label = new QLabel("Status Table");
        QTableWidget* table = new QTableWidget(10, 1);

        std::unique_ptr<BaseWidget> secondaryBase = std::make_unique<BaseWidget>(style::NONE);

        StatusList<S> statusList {};
        std::function<StatusList<S>()> fetchStatusFunction {};
        std::function<void(void*)> removeStatusFunction {};

    public:
        StatusTable(const std::string& _label, std::function<StatusList<S>()> _fsFunc, const style::StyleStruct& _style = style::BASE) {
            if (_style.styleID != style::styleID::BASE) {
                base = std::make_unique<BaseWidget>(_style);
                style = _style;
            }

            label->setText(_label.c_str());
            fetchStatusFunction = std::move(_fsFunc);

            // set up table widget and layout
            base->addWidget(label, 0, 0, 1, 1);
            base->addWidget(table, 1, 0, 1, 1);
            if (style.styleID == style::styleID::BASE)
                base->addWidget(secondaryBase.get(), 2, 0, 1, 1);

            if (style.styleID == style::styleID::BASE) label->setObjectName("bannerLabel");
            label->setAlignment(Qt::AlignCenter);

            // set up table
            table->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Expanding);
            table->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
            table->setEditTriggers(QAbstractItemView::NoEditTriggers);
            table->setSelectionMode(QAbstractItemView::NoSelection);
            table->setHorizontalHeaderLabels({_label.c_str()});
            table->horizontalHeader()->setStretchLastSection(true);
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
                statusList[row]->AssignFunction(removeStatusFunction);
                table->setCellWidget(row, 0, statusList[row]->GetBaseWidget());
            }
        }

        void ClearTable() {
            // remove any current data
            for (int row = 0; row < statusList.size(); row++) {
                table->setCellWidget(row, 0, nullptr);
            }
            statusList.clear();
        }

        void AssignStatusRemovalFunction(std::function<void(void*)> _rsFunc) {
            removeStatusFunction = std::move(_rsFunc);

            for (auto& status : statusList) {
                status->AssignFunction(removeStatusFunction);
            }
        }

        [[nodiscard]] BaseWidget* GetBase() const { return base.get(); }
        [[nodiscard]] QWidget* GetBaseWidget() const { return base.get(); };
        [[nodiscard]] BaseWidget* GetSecondaryBase() const { return secondaryBase.get(); };
        [[nodiscard]] QTableWidget* GetTableWidget() const { return table; }
        [[nodiscard]] Status<S>* GetSelectedStatus() const {
            int row = table->currentRow();
            if (row >= statusList.size()) return nullptr;
            return statusList[row].get();
        }
};

#endif //TIMETABLINGAPP_STATUSTABLE_H
