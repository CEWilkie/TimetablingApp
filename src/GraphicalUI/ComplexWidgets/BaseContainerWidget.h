//
// Created by cew05 on 22/10/2024.
//

#ifndef TIMETABLINGAPP_BASECONTAINERWIDGET_H
#define TIMETABLINGAPP_BASECONTAINERWIDGET_H

#include "../QInclude.h"
#include "Style.h"


class BaseWidget {
    private:
        std::unique_ptr<QWidget> base = std::make_unique<QWidget>();
        QGridLayout* layout = new QGridLayout(base.get());
        std::unique_ptr<QLabel> containerLabel = std::make_unique<QLabel>("");
        style::styleID styleID {style::styleID::NONE};
        bool autosizeLabel = true;

    public:
        explicit BaseWidget(const style::StyleStruct& _style = style::NONE, const std::string& _label = "CONTAINER_LABEL_UNSET") {
            base->setObjectName(_style.styleName);
            base->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

            layout->setAlignment(Qt::AlignTop);

            containerLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            containerLabel->setObjectName("bannerLabel");
            containerLabel->setAlignment(Qt::AlignCenter);

            styleID = _style.styleID;
            if (styleID == style::styleID::BASELABELLED) {
                containerLabel->setText(_label.c_str());
                layout->addWidget(containerLabel.get(), 0, 0, 1, 1);
            }
        }

        void addWidget(QWidget* _widget, int _row, int _column, int _rowSpan, int _columnSpan) const {
            layout->addWidget(_widget, _row, _column, _rowSpan, _columnSpan);
            if (autosizeLabel && styleID == style::styleID::BASELABELLED) {
                layout->removeWidget(containerLabel.get());
                layout->addWidget(containerLabel.get(), 0, 0, 1, layout->columnCount());
            }
        }

        void addWidget(QWidget* _widget, int _row, int _column, int _rowSpan, int _columnSpan, Qt::AlignmentFlag _alignment) const {
            layout->addWidget(_widget, _row, _column, _rowSpan, _columnSpan, _alignment);
            if (autosizeLabel && styleID == style::styleID::BASELABELLED) {
                layout->removeWidget(containerLabel.get());
                layout->addWidget(containerLabel.get(), 0, 0, 1, layout->columnCount());
            }
        }

        void addWidgets(const std::vector<QWidget*>& _widgets, int _row, int _column) {
            int offset = 0;

            for (auto& widget : _widgets) {
                layout->addWidget(widget, _row, _column + offset);
                offset++;
            }

            if (autosizeLabel && styleID == style::styleID::BASELABELLED) {
                layout->removeWidget(containerLabel.get());
                layout->addWidget(containerLabel.get(), 0, 0, 1, layout->columnCount());
            }
        }

        void setLabelPosition(int _row, int _column, int _rowSpan, int _columnSpan) {
            if (styleID != style::styleID::BASELABELLED) return;

            layout->addWidget(containerLabel.get(), _row, _column, _rowSpan, _columnSpan);
            autosizeLabel = false;
        }

        void setSizePolicy(QSizePolicy::Policy _hor, QSizePolicy::Policy _ver) {
            base->setSizePolicy(_hor, _ver);
            containerLabel->setSizePolicy(_hor, QSizePolicy::Fixed);
        }

        [[nodiscard]] QWidget* get() const { return base.get(); };
        [[nodiscard]] QGridLayout* GetLayout() const { return layout; };
};

#endif //TIMETABLINGAPP_BASECONTAINERWIDGET_H
