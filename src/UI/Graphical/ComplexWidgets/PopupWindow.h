//
// Created by cew05 on 01/12/2024.
//

#ifndef TIMETABLINGAPP_POPUPWINDOW_H
#define TIMETABLINGAPP_POPUPWINDOW_H

#include <memory>

#include <QMainWindow>
#include "BaseContainerWidget.h"
#include "Style.h"

class PopupWindow {
    private:
        std::unique_ptr<QMainWindow> window = std::make_unique<QMainWindow>();
        BaseWidget base;
        QWidget* inputObject {};

    public:
        explicit PopupWindow(const std::string& _title, QWidget* _inputObject, const style::StyleStruct& _style = style::BASELABELLED) {
            window->setWindowTitle(_title.c_str());
            base = BaseWidget(_style, "Please enter an Input");

            inputObject = _inputObject;
            inputObject->setParent(base.get());
            base.addWidget(_inputObject, 1, 0, 1 ,1);
        }

        [[nodiscard]] QWidget* GetInputWidget() const { return inputObject; }
};

#endif //TIMETABLINGAPP_POPUPWINDOW_H
