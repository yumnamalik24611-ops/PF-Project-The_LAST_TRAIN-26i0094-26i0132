// physics.cpp
// Moving around the building and changing energy / time / score

#include <iostream>
#include <fstream>
#include <cstring>
#include "physics.h"
#include "util.h"
#include "switches.h"
#include "logger.h"
#include "level.h"
using namespace std;

void changeResources(int dEnergy, int dTime)
{
    energy = energy + dEnergy;
    timeLeft = timeLeft + dTime;
    clampValue(energy, maxEnergy);
    clampValue(timeLeft, maxTime);
}

void addScore(int points)
{
    score = score + points;
    cout << "  (+" << points << " points)" << endl;
}

void moveMenu()
{
    int options[TOTAL_ROOMS];
    int n = 0;

    cout << endl << "Where do you want to go?" << endl;
    for (int r = 0; r < TOTAL_ROOMS; r++)
    {
        int type = conn[currentRoom][r];
        if (type == NONE)
            continue;

        if (type == WALL)
        {
            cout << "   (solid wall to ";
            printRoomCode(r);
            cout << ", no way through)" << endl;
            continue;
        }

        options[n] = r;
        n++;
        cout << " " << n << ". ";
        printRoomCode(r);
        cout << " " << roomName[r];
        if (type == DOOR)
            cout << " (door)";
        else if (type == WINDOW)
            cout << " (window)";
        else if (type == STAIRS)
            cout << " (stairs)";
        else if (type == LOCKED)
            cout << " (locked door)";
        cout << endl;
    }

    if (n == 0)
    {
        cout << "No doors, windows or stairs here. Try the lift." << endl;
        return;
    }

    cout << " 0. Back" << endl << "Choice: ";
    int choice = readNumber(0, n);
    if (choice == 0)
        return;

    int target = options[choice - 1];
    int type = conn[currentRoom][target];

    if (type == LOCKED && inventory[KEY] == 0)
    {
        cout << "The door is locked. You need the Master Key." << endl;
        return;
    }

    currentRoom = target;
    if (type == WINDOW)
    {
        changeResources(-3, -2);
        addHistory(ACT_WINDOW);
        cout << "You climb through the window into ";
    }
    else
    {
        changeResources(-2, -1);
        addHistory(ACT_MOVE);
        if (type == LOCKED)
            cout << "You unlock the door with the Master Key and go into ";
        else
            cout << "You walk into ";
    }
    printRoomCode(currentRoom);
    cout << " " << roomName[currentRoom] << "." << endl;
}

bool isLift1Stop(int r)
{
    for (int i = 0; i < 4; i++)
        if (lift1Stops[i] == r)
            return true;
    return false;
}

bool isLift2Stop(int r)
{
    for (int i = 0; i < 3; i++)
        if (lift2Stops[i] == r)
            return true;
    return false;
}

void liftMenu()
{
    int options[4];
    int n = 0;
    bool lift2 = false;

    if (isLift1Stop(currentRoom))
    {
        // lift 1 only goes to the other floor
        for (int i = 0; i < 4; i++)
            if (floorOf(lift1Stops[i]) != floorOf(currentRoom))
                options[n++] = lift1Stops[i];
    }
    else if (isLift2Stop(currentRoom))
    {
        lift2 = true;
        for (int i = 0; i < 3; i++)
            if (lift2Stops[i] != currentRoom)
                options[n++] = lift2Stops[i];
    }
    else
    {
        cout << "There is no lift in this room." << endl;
        return;
    }

    cout << endl << (lift2 ? "Lift 2" : "Lift 1") << " - choose a stop:" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << " " << i + 1 << ". ";
        printRoomCode(options[i]);
        cout << " " << roomName[options[i]] << endl;
    }
    cout << " 0. Back" << endl << "Choice: ";
    int choice = readNumber(0, n);
    if (choice == 0)
        return;

    // lift 2 needs power (checked in switches.cpp)
    if (lift2 && !lift2Allowed())
        return;

    currentRoom = options[choice - 1];
    changeResources(-4, -3);
    addHistory(ACT_LIFT);
    cout << "The lift takes you to ";
    printRoomCode(currentRoom);
    cout << " " << roomName[currentRoom] << "." << endl;
}
