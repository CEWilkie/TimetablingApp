//
// Created by cew05 on 22/10/2024.
//

#include "StatusTable.h"

Status::Status(const std::string &_l) {
    statusBase->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    statusName->setText(_l.c_str());

    // add to layout
    statusLayout->addWidget(statusName, 0, 0, 1, 2, Qt::AlignLeft);
    statusLayout->addWidget(actionLabel, 1, 0, 1, 1, Qt::AlignLeft);
    statusLayout->addWidget(actionIcon, 1, 1, 1, 1, Qt::AlignRight);

    statusName->setObjectName("ttSlotInfo");
    actionIcon->setObjectName("actionIcon");
    actionIcon->setFixedSize(15, 15);
}


StatusTable::StatusTable(const std::string& _label, std::function<StatusList()> _fsFunc) {
    label->setText(_label.c_str());
    fetchStatusFunction = std::move(_fsFunc);

    // set up table widget and layout
    base->layout->addWidget(label, 0, 0, 1, 1);
    base->layout->addWidget(table, 1, 0, 1, 1);

    label->setObjectName("bannerLabel");
    label->setAlignment(Qt::AlignCenter);

    // set up table
    table->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Expanding);
    table->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionMode(QAbstractItemView::NoSelection);
    table->setHorizontalHeaderLabels({_label.c_str()});
    table->setColumnWidth(0, 200);
}

void StatusTable::PopulateTable() {
    // remove prior data
    for (int row = 0; row < statusList.size(); row++) {
        table->setCellWidget(row, 0, nullptr);
    }
    statusList.clear();

    // retrieve status data
    statusList = fetchStatusFunction();

    // apply to table
    for (int row = 0; row < statusList.size(); row++) {
        table->setCellWidget(row, 0, statusList[row]->GetBaseWidget());
    }
}