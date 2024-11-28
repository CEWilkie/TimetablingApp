//
// Created by cew05 on 28/11/2024.
//

#ifndef TIMETABLINGAPP_PROMPTEDINPUT_H
#define TIMETABLINGAPP_PROMPTEDINPUT_H

#include <QLineEdit>
#include <QLabel>
#include <QGridLayout>

/**
 * @brief
 * Generic Prompt + Input pair. Input may be a QLineEdit or QComboBox as determined via
 * template arg Q.
 *
 * <br>
 * Requires manual placement into a layout from callable function
 */

template<class Q>
class PromptedInput {
    private:
        std::unique_ptr<QLabel> label = std::make_unique<QLabel>();
        std::unique_ptr<Q> input = std::make_unique<Q>();

    public:
        explicit PromptedInput(const std::string& _prompt, const style::StyleStruct& _style = style::NONE) {
            label->setText(_prompt.c_str());
        }

        /**
         * @brief
         * Specific Constructor for when class Q is a QComboBox
         *
         * <br> Should not use with non-ComboBox input fields
         */

        PromptedInput(const std::string& _prompt, const std::vector<std::string>& _options, const style::StyleStruct& _style = style::NONE) {
            label->setText(_prompt.c_str());

            try {
                // turns vector of string into Qt's own supported types
                QList<QString> options;
                for (const auto& option : _options) {
                    options.push_back(QString(option.c_str()));
                }

                ((QComboBox *) input.get())->addItems(options);
            } catch (const std::exception& e) {
                // non-suitable widget utilised
                printf("WARNING, NON-SUITABLE WIDGET TYPE USED (SHOULD BE QComboBox)\n %s\n", e.what());
            }
        }

        [[nodiscard]] QLabel* GetLabelWidget() { return label.get(); };
        [[nodiscard]] Q* GetInputWidget() { return input.get(); };
        [[nodiscard]] std::vector<QWidget*> GetWidgets() { return {label.get(), input.get()}; };
        [[nodiscard]] std::string Text() { return input->text().toStdString(); };
};




#endif //TIMETABLINGAPP_PROMPTEDINPUT_H
