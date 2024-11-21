//
// Created by cew05 on 11/10/2024.
//

#include "Group.h"

//Group::Group();

std::vector<Module*> Group::GetModules() const {
    std::vector<Module*> modules;
    for (auto& gm : moduleGroups) {
        modules.push_back(gm->GetParentModule());
    }
    return modules;
}