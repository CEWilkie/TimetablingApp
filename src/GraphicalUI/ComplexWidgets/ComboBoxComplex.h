//
// Created by cew05 on 30/11/2024.
//

#ifndef TIMETABLINGAPP_COMBOBOXCOMPLEX_H
#define TIMETABLINGAPP_COMBOBOXCOMPLEX_H

#include "BaseContainerWidget.h"
#include "PromptedInput.h"

template<class Obj>
class ComboBoxObjects : public QComboBox {
    private:
        std::vector<std::unique_ptr<Obj>> objects;

    public:
        ComboBoxObjects() = default;

        void addItems(const std::vector<Obj>& _objects, const std::vector<std::string>& _labels) {
            int o = 0;
            for (const auto& label : _labels) {
                QComboBox::addItem(label.c_str());
                if (o < _objects.size())
                    objects.push_back(std::make_unique<Obj>(_objects[o]));
                else
                    objects.push_back(nullptr);

                o++;
            }
        }

        void setCurrentObject(Obj _object) {
            for (int i = 0; i < objects.size(); i++) {
                if (_object == *objects[i]) {
                    QComboBox::setCurrentIndex(i);
                }
            }
        }

        [[nodiscard]] std::string getCurrentText() const {
            return QComboBox::currentText().toStdString();
        }

        [[nodiscard]] Obj* getCurrentObject() const {
            if (objects.empty()) return nullptr;

            auto index = QComboBox::currentIndex();
            if (index == -1) return nullptr;

            return objects[index].get();
        }

        void clear() {
            objects.clear();

            int items = QComboBox::count();
            for (int i = 0; i < items; i++ )
                QComboBox::removeItem(0);
        }

};

template<class Obj>
using PromptedObjectMenu = PromptedInput<ComboBoxObjects<Obj>>;


#endif //TIMETABLINGAPP_COMBOBOXCOMPLEX_H
