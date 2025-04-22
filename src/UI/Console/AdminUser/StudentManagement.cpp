//
// Created by cew05 on 15/04/2025.
//

#include "../ConsoleApplication.h"

using namespace Timetabling;

cmdResult ConsoleApplication::cmdGroup(const Args &_args)
{
    cmdResult res = checkPermissions();
    if (res != CMD_OK) return res;

    // Ensure required arguments exist
    if (hasArgument(_args, "groupID", 0) != CMD_OK) return CMD_FAIL;
    if (hasArgument(_args, "mode", 1) != CMD_OK) return CMD_FAIL;
    if (hasArgument(_args, "objName", 2) != CMD_OK) return CMD_FAIL;
    if (hasArgument(_args, "objID", 3) != CMD_OK) return CMD_FAIL;

    // Retrieve arguments
    std::string groupID = _args[0], mode = _args[1], objName = _args[2], objID = _args[3];
    if (isNumerical(groupID, "groupID") != CMD_OK) return CMD_FAIL;
    if (isNumerical(objID, "objID") != CMD_OK) return CMD_FAIL;
    if (mode != "add" && mode != "remove")
    {
        lastErrMsg = "Mode must be either <add> or <remove>";
        return CMD_FAIL;
    }

    int gID = std::stoi(groupID), oID = std::stoi(objID);

    // Ensure group exists
    Groups::GroupPtr group = Groups::getGroup(gID);
    if (group == nullptr)
    {
        lastErrMsg = "No such group with id " + groupID;
        return CMD_FAIL;
    }


    if (objName == "Student")
    {
        Accounts::StudentPtr student = Accounts::getStudent(oID);
        if (student == nullptr)
        {
            lastErrMsg = "No such Student with id " + objID + " (use only the numerical id)";
            return CMD_FAIL;
        }

        std::vector<int> ids = {oID};

        auto func = (mode == "add" ? Groups::addStudentsToGroup : Groups::removeStudentsFromGroup);
        if (!func(ids, gID)) return CMD_FAIL;

        if (mode == "add")
            printf("Added Student %s to group %s!", student->idStr().c_str(), group->name().c_str());
        else
            printf("Removed Student %s from group %s!", student->idStr().c_str(), group->name().c_str());
    }
    else if (objName == "Module")
    {
        Modules::ModulePtr module = Modules::getModule(oID);
        if (module == nullptr)
        {
            lastErrMsg = "No such Module with id " + objID;
            return CMD_FAIL;
        }

        auto func = (mode == "add" ? Modules::addModuleToGroup : Modules::removeModuleFromGroup);
        if (!func(oID, gID)) return CMD_FAIL;

        if (mode == "add")
            printf("Added Module %s to group %s!", module->name().c_str(), group->name().c_str());
        else
            printf("Removed Module %s from Group %s!", module->name().c_str(), group->name().c_str());
    }
    else
    {
        lastErrMsg = "Argument objName must be either <Student> or <Module>";
        return CMD_FAIL;
    }

    return CMD_OK;
}

cmdResult ConsoleApplication::cmdModule(const Args &_args)
{
    cmdResult res = checkPermissions();
    if (res != CMD_OK) return res;

    // Ensure required arguments exist
    if (hasArgument(_args, "moduleID", 0) != CMD_OK) return CMD_FAIL;
    if (hasArgument(_args, "mode", 1) != CMD_OK) return CMD_FAIL;
    if (hasArgument(_args, "objName", 2) != CMD_OK) return CMD_FAIL;
    if (hasArgument(_args, "objID", 3) != CMD_OK) return CMD_FAIL;

    // Retrieve arguments
    std::string moduleID = _args[0], mode = _args[1], objName = _args[2], objID = _args[3];
    if (isNumerical(moduleID, "moduleID") != CMD_OK) return CMD_FAIL;
    if (mode != "add" && mode != "remove")
    {
        lastErrMsg = "Mode must be either <add> or <remove>";
        return CMD_FAIL;
    }

    int mID = std::stoi(moduleID), oID = std::stoi(objID);

    // Ensure module exists
    Modules::ModulePtr module = Modules::getModule(mID);
    if (module == nullptr)
    {
        lastErrMsg = "No such group with id " + moduleID;
        return CMD_FAIL;
    }

    if (objName == "Staff")
    {
        Accounts::StaffPtr staff = Accounts::getStaff(oID);
        if (staff == nullptr)
        {
            lastErrMsg = "No such Staff with id " + objID + " (use only the numerical id)";
            return CMD_FAIL;
        }

        std::vector<int> ids = {oID};


        auto func = (mode == "add" ? Modules::addStaffToModule : Modules::removeStaffFromModule);
        if (!func(mID, oID)) return CMD_FAIL;

        if (mode == "add")
            printf("Added Staff %s to module %s!", staff->accountOwner().c_str(), module->name().c_str());
        else
            printf("Removed Staff %s from module %s!", staff->accountOwner().c_str(), module->name().c_str());
    }
    else
    {
        lastErrMsg = "Argument objName must be <Staff>";
        return CMD_FAIL;
    }

    return CMD_OK;
}