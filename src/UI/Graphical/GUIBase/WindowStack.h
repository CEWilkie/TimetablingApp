//
// Created by cew05 on 08/04/2025.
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
    public:

        // Do not add windows to the stacked widget before the QApplication is created as stackedWidget cannot exist.
        void AddWindow(const WINDOWID _id, BasicWindow* _window);
        void SwitchWindow(const WINDOWID _id);
        BasicWindow* GetWindow(const WINDOWID _id) const;


    private:
        std::unique_ptr<QStackedWidget> stackedWidget {}; // init null
        std::unordered_map<WINDOWID, std::unique_ptr<BasicWindow>> windows;

        void CreateStackedWidget();

};

// This is necessary otherwise the blasted thing deletes itself off the stack
inline std::unique_ptr<WindowStack> windowStack = std::make_unique<WindowStack>();

#endif //TIMETABLINGAPP_WINDOWSTACK_H
