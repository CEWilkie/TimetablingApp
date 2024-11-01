//
// Created by cew05 on 11/10/2024.
//

#include "Group.h"

//Group::Group();

GroupModules Group::GetModules() const {
    GroupModules gm;
    for (auto& module : modules) {
        gm.push_back(module);
    }
    return gm;
}