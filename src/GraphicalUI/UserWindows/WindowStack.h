//
// Created by cew05 on 15/10/2024.
//

#ifndef TIMETABLINGAPP_WINDOWSTACK_H
#define TIMETABLINGAPP_WINDOWSTACK_H

#include "BasicWindow.h"

// Enum id for each unique window for managing the window stack

enum class WINDOWID {
    LOGIN, STUDENTHOME, ADMINHOME,
};

/*
 * Used globally amongst the windows to interchange between UIs
 * ie Login Window -> Student Page -> Back to Login Window -> Admin Page
 */

struct WindowStack {
    private:
        std::unique_ptr<QStackedWidget> stackedWidget {}; // init null
        std::unordered_map<WINDOWID, std::unique_ptr<BasicWindow>> windows;

        void CreateStackedWidget() {
            // initialise and set up QSW
            stackedWidget = std::make_unique<QStackedWidget>();
            stackedWidget->resize(800,500);
        }

    public:


        // Do not add windows to the stacked widget before the QApplication is created as stackedWidget cannot exist.
        void AddWindow(const WINDOWID _id, BasicWindow* _window) {
            // ensure stackedWidget is created.
            if (stackedWidget == nullptr) CreateStackedWidget();

            windows[_id].reset(_window);
            stackedWidget->addWidget(windows.at(_id)->Window());
        };

        void SwitchWindow(const WINDOWID _id) {
            if (windows.count(_id) < 1 || windows.at(_id) == nullptr) {
                return;
            }

            stackedWidget->setCurrentWidget(windows.at(_id)->Window());
            stackedWidget->show();
        }

        BasicWindow* GetWindow(const WINDOWID _id) const {
            return windows.count(_id) < 1 ? nullptr : windows.at(_id).get();
        }

};

// This is necessary otherwise the blasted thing deletes itself off the stack
inline std::unique_ptr<WindowStack> windowStack = std::make_unique<WindowStack>();

#endif //TIMETABLINGAPP_WINDOWSTACK_H
