//
// Created by cew05 on 05/04/2025.
//

#include "TimetableAPI.h"

using namespace SQLiteInterface;
using namespace Timetabling;

RecordPtr Modules::createModule(const std::string& _moduleName) {
    Table::values data = {_moduleName};
    bool success = MODULES.Create(data);
    if (!success) return nullptr;

    // return record of new module

}

RecordPtr Modules::removeModule(int) {
    return SQLiteInterface::RecordPtr();
}

ModifiableRecordPtr Modules::getModule(int) {
    return SQLiteInterface::ModifiableRecordPtr();
}

Records Modules::getModules() {
    return SQLiteInterface::Records();
}

Records Modules::getStudentModules(int) {
    return SQLiteInterface::Records();
}

Records Modules::getGroupModules(int) {
    return SQLiteInterface::Records();
}

bool Modules::addModuleToGroup(int) {
    return false;
}

bool Modules::removeModuleFromGroup(int) {
    return false;
}
