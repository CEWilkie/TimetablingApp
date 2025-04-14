//
// Created by cew05 on 08/04/2025.
//

#include "WindowStack.h"

void WindowStack::CreateStackedWidget()
{
    // initialise and set up QSW
    stackedWidget = std::make_unique<QStackedWidget>();
    stackedWidget->resize(800,500);
}

void WindowStack::AddWindow(const WINDOWID _id, BasicWindow *_window)
{
    // ensure stackedWidget is created.
    if (stackedWidget == nullptr) CreateStackedWidget();

    windows[_id].reset(_window);
    stackedWidget->addWidget(windows.at(_id)->Window());
}

void WindowStack::SwitchWindow(const WINDOWID _id)
{
    if (windows.count(_id) < 1 || windows.at(_id) == nullptr) {
        return;
    }

    stackedWidget->setCurrentWidget(windows.at(_id)->Window());
    stackedWidget->show();
}

BasicWindow *WindowStack::GetWindow(const WINDOWID _id) const
{
    return windows.count(_id) < 1 ? nullptr : windows.at(_id).get();
}

