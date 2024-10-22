//
// Created by cew05 on 22/10/2024.
//

#ifndef TIMETABLINGAPP_BASECONTAINERWIDGET_H
#define TIMETABLINGAPP_BASECONTAINERWIDGET_H

#include "../QInclude.h"

struct BaseWidget {
    std::unique_ptr<QWidget> base = std::make_unique<QWidget>();
    QGridLayout* layout = new QGridLayout(base.get());

    BaseWidget() {
        base->setObjectName("baseContainerWidget");
        base->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    }

    [[nodiscard]] QWidget* get() const { return base.get(); };
};


#endif //TIMETABLINGAPP_BASECONTAINERWIDGET_H
