//
// Created by cew05 on 21/11/2024.
//

#ifndef TIMETABLINGAPP_STYLE_H
#define TIMETABLINGAPP_STYLE_H

#include <string>

namespace style {

    enum class styleID : int {
        NONE, BASE, BASELABELLED,
    };

    struct StyleStruct {
        std::string styleName;
        style::styleID styleID;
    };


    static const StyleStruct NONE{"", styleID::NONE};
    static const StyleStruct BASE {"baseContainerWidget", styleID::BASE};
    static const StyleStruct BASELABELLED {"baseContainerWidget", styleID::BASELABELLED};

}


#endif //TIMETABLINGAPP_STYLE_H
