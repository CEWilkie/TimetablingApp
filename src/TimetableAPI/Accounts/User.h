//
// Created by cew05 on 08/04/2025.
//

#ifndef TIMETABLINGAPP_USER_H
#define TIMETABLINGAPP_USER_H

#include "TimetableAPI.h"

namespace Timetabling::Accounts {
    class User {
        public:
            User();
            explicit User(const ModifiableRecord& _record);
            ~User();

            bool setOwner(const std::string& _firstName, const std::string& _lastName);
            bool setPassword(const std::string& _rawPass);
            bool pushUpdate();
            void markToDelete();

            enum Type { student, staff, admin, generic };
            Type userType();
            int id();
            std::string accountOwner();
            std::pair<int, std::string> getError();

        protected:
            Type accountType { generic };

            ModifiableRecord record;
            int err { SQLITE_OK};
            std::string errMsg;
    };

    class Student : public User {
        public:
            Student();
            explicit Student(const ModifiableRecord& _record);
            explicit Student(const Record& _record);

            std::string idStr();
            bool setType(char _newType);

            char type();
            double attendance();
    };

    class Staff : public User {
        public:
            Staff();
            explicit Staff(const ModifiableRecord &_record);
            explicit Staff(const Record& _record);

            bool setUsername(const std::string& _newUser);
            bool setAdmin(bool _isAdmin);

            std::string userName();
            bool admin();
    };
}

#endif //TIMETABLINGAPP_USER_H
