//
// Created by cew05 on 23/04/2025.
//

/*
 * As instructed by the documentation from the QtDocs
 * Available: https://doc.qt.io/qt-6/qtest-overview.html
 * and: https://doc.qt.io/qt-6/qttestlib-tutorial1-example.html
 *
 * Accessed: 23 April 2025
 */

#include "SQLiteInterface.h"
#include "TimetableAPI.h"

#include <QObject>
#include <QTest>

class TimetablingAPITest : public QObject {
    Q_OBJECT

    private:
        std::string staffUser = "tstStaffUser";
        std::string moduleName = "Test Module";
        std::string groupName = "Test Group";
        std::string roomBuilding = "JC";
        int roomNum = 5;
        std::string sessionTypeName = "Test SessionType";


    private slots:

        void init()
        {
            Timetabling::dataBase = "../" + SQLiteInterface::timetableTest;
        }

        void cleanup()
        {
            Timetabling::dataBase = SQLiteInterface::timetable;
        }

        void testConnection()
        {
            using namespace SQLiteInterface;
            Connection c = Connection("../" + timetable, SQLITE_OPEN_READONLY);
            int res = c.executeUnchecked("select * from Student");

            QCOMPARE(res, SQLITE_OK);
        }

        void testCorrectUserLogin() // TC-01
        {
            Timetabling::dataBase = "../" + SQLiteInterface::timetable;

            char type = 'N';
            int userID = 1189465;
            std::string password = "password";

            auto student = Timetabling::Accounts::studentAttemptLogin(type, userID, password);

            Timetabling::dataBase = SQLiteInterface::timetable;
            QCOMPARE_NE(student, nullptr);
        }

        void testIncorrectUserLogin() // TC-02
        {
            Timetabling::dataBase = "../" + SQLiteInterface::timetable;

            char type = 'N';
            int userID = 1189465;
            std::string password = "Wrong Password";

            auto student = Timetabling::Accounts::studentAttemptLogin(type, userID, password);

            Timetabling::dataBase = SQLiteInterface::timetable;
            QCOMPARE(student, nullptr);
        }

        void testStudentCreation() // TC-03
        {
            auto student = Timetabling::Accounts::createStudent('N', "Test Student");

            QCOMPARE_NE(student, nullptr);
        }

        void testStudentDeletion() //TC-05A
        {
            auto students = Timetabling::Accounts::getStudents();

            for (auto &student: students) {
                QCOMPARE_NE(Timetabling::Accounts::removeStudent(student.id()), nullptr);
            }
        }

        void testStaffCreation() // TC-04
        {
            auto staff = Timetabling::Accounts::createStaff(staffUser, "Account Owner");

            QCOMPARE_NE(staff, nullptr);
        }

        void testModuleCreation() // TC-06
        {
            auto module = Timetabling::Modules::createModule(moduleName);

            QCOMPARE_NE(module, nullptr);
        }

        void testCreateGroup() // TC-08
        {
            auto group = Timetabling::Groups::createGroup(groupName);

            QCOMPARE_NE(group, nullptr);
        }

        void testCreateRoom() // TC-10
        {
            auto room = Timetabling::Sessions::createRoom(roomBuilding, roomNum, 150);

            QCOMPARE_NE(room, nullptr);
        }

        void testCreateSessionType() // TC-12
        {
            auto sessionType = Timetabling::Sessions::createSessionType(sessionTypeName);

            QCOMPARE_NE(sessionType, nullptr);
        }

        void testCreateSessionRequirements() // TC-14A
        {
            using namespace Timetabling;

            auto module = Modules::getModule(moduleName);
            auto group = Groups::getGroup(groupName);
            auto staff = Accounts::getStaff(staffUser);

            bool res;
            res = Modules::addModuleToGroup(module->id(), group->id());
            QCOMPARE(res, true);

            res = Modules::addStaffToModule(module->id(), staff->id());
            QCOMPARE(res, true);
        }


        void testCreateSession() // TC-14B
        {
            using namespace Timetabling;

            auto module = Modules::getModule(moduleName);
            auto group = Groups::getGroup(groupName);
            auto staff = Accounts::getStaff(staffUser);
            auto type = Sessions::getSessionType(sessionTypeName);
            auto room = Sessions::getRoom(roomBuilding, roomNum);

            int typeID = std::stoi(type->Get("id"));
            std::string startTime = "23-04-2025 13:00";
            std::string duration = "01:00";

            auto session =
                    Sessions::createSession(module->id(), group->id(),staff->id(), typeID,
                                            room->id(),Time::getDateTime(startTime),
                                            Time::getTime(duration));

            QCOMPARE_NE(session, nullptr);
        }

        void testGetGroupSessions() // TC-15
        {
            auto group = Timetabling::Groups::getGroup(groupName);

            auto sessions = Timetabling::Sessions::getGroupSessions(group->id());
            std::vector<Timetabling::Sessions::Session> comp {};

            QCOMPARE_NE(sessions, comp);
        }

        void testGetStaffSessions() // TC-16
        {
            auto staff = Timetabling::Accounts::getStaff(staffUser);

            auto sessions = Timetabling::Sessions::getStaffSessions(staff->id());
            std::vector<Timetabling::Sessions::Session> comp {};

            QCOMPARE_NE(sessions, comp);
        }

        void testRemoveSession() // TC-18
        {
            auto sessions = Timetabling::Sessions::getSessions();

            for (auto& session : sessions)
            {
                QCOMPARE_NE(Timetabling::Sessions::removeSession(session.id()), nullptr);
            }
        }

        void testStaffDeletion() //TC-05B
        {
            auto staff = Timetabling::Accounts::getStaff();

            for (auto &staffAcc: staff) {
                QCOMPARE_NE(Timetabling::Accounts::removeStaff(staffAcc.id()), nullptr);
            }
        }

        void testRemoveModule() // TC-07
        {
            auto module = Timetabling::Modules::getModule(moduleName);

            QCOMPARE_NE(Timetabling::Modules::removeModule(module->id()), nullptr);
        }

        void testRemoveGroup() // TC-09
        {
            auto group = Timetabling::Groups::getGroup(groupName);

            QCOMPARE_NE(Timetabling::Groups::removeGroup(group->id()), nullptr);
        }

        void testRemoveRoom() // TC-11
        {
            auto room = Timetabling::Sessions::getRoom(roomBuilding, roomNum);

            QCOMPARE_NE(Timetabling::Sessions::removeRoom(room->id()), nullptr);
        }

        void testRemoveSessionType() // TC-13
        {
            auto sessionType = Timetabling::Sessions::getSessionType(sessionTypeName);

            int sessionID = std::stoi(sessionType->Get("id"));

            QCOMPARE_NE(Timetabling::Sessions::removeSessionType(sessionID), nullptr);
        }
};

QTEST_MAIN(TimetablingAPITest)
#include "TimetablingAPITest.moc"
