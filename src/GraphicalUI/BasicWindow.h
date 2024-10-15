//
// Created by cew05 on 10/10/2024.
//

#ifndef TIMETABLINGAPP_BASICWINDOW_H
#define TIMETABLINGAPP_BASICWINDOW_H

#include <QMainWindow>
#include <QMenuBar>
#include <QPushButton>
#include <QStackedWidget>
#include <QGridLayout>
#include <QException>

// Enum id for each unique window for managing the window stack

enum class WINDOWID {
    LOGIN, STUDENTHOME, ADMINHOME,
};


/*
 *
 */

class BasicWindow {
    protected:
        // Universal Window Body objects
        QMainWindow* window = new QMainWindow;
        QWidget* centralWidget = new QWidget(window);
        QGridLayout* layout = new QGridLayout(centralWidget);

        // Menubar
        QMenu* userOptions = new QMenu;

    public:
        explicit BasicWindow();
        [[nodiscard]] QMainWindow* Window() const {return window;}

    public slots:
        void LogOut();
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
            stackedWidget->resize(500,500);
        }

    public:
        // Do not add windows to the stacked widget before the QApplication is created as stackedWidget cannot exist.
        void AddWindow(const WINDOWID _id, const BasicWindow& _window) {
            // ensure stackedWidget is created.
            if (stackedWidget == nullptr) CreateStackedWidget();

            windows[_id] = std::make_unique<BasicWindow>(_window);
            printf("%d %s\n", (int)_id, windows.at(_id) == nullptr ? "null" : "not null");
            stackedWidget->addWidget(_window.Window());
        };

        void SwitchWindow(const WINDOWID _id) {
            printf("%d\n", (int)_id);
            printf("%zu\n", windows.size());
            printf("%s\n", windows.at(_id) == nullptr ? "null" : "not null");
            if (windows.count(_id) < 1 || windows.at(_id) == nullptr) {
                return;
            }

            stackedWidget->setCurrentWidget(windows.at(_id)->Window());
            stackedWidget->show();
            printf("%zu\n", windows.size());
        }

        BasicWindow* GetWindow(const WINDOWID _id) const {
            return windows.count(_id) < 1 ? nullptr : windows.at(_id).get();
        }

};

// This is necessary otherwise the blasted thing deletes itself off the stack
inline std::unique_ptr<WindowStack> windowStack = std::make_unique<WindowStack>();

#endif //TIMETABLINGAPP_BASICWINDOW_H
