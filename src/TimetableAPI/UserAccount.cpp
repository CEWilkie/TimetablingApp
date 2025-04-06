//
// Created by cew05 on 05/04/2025.
//

#include "TimetableAPI.h"

using namespace SQLiteInterface;
using namespace Timetabling::Account;

User::User() : ModifiableRecord() {}

User::~User() {
    if (!oldData) return;

    // Update user account
    PushUpdate();
}


Student::Student() : User() {

}
