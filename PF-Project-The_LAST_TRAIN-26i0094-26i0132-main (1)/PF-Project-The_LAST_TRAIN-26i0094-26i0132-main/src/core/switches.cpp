// switches.cpp
// Locks, the lift power, the cabinet code and the puzzle items

#include <iostream>
#include <fstream>
#include <cstring>
#include "switches.h"
#include "util.h"
#include "physics.h"
#include "logger.h"
using namespace std;

// lift 2 works normally if the fuse is installed and we have the lift pass.
// if not, the emergency card can be used (3 trips).
// returns true if the lift is allowed to go
bool lift2Allowed()
{
    if (fuseInstalled && inventory[PASS] > 0)
        return true;

    if (inventory[CARD] > 0 && emergencyTrips > 0)
    {
        emergencyTrips--;
        cout << "You use the Emergency Access Card. Trips left: " << emergencyTrips << endl;
        return true;
    }

    if (!fuseInstalled)
        cout << "Lift 2 has no power. The Fuse must be installed in the Control Room." << endl;
    else
        cout << "Lift 2 needs the Lift Pass." << endl;
    return false;
}

bool installFuse()
{
    if (currentRoom != panelRoom)
    {
        cout << "The fuse goes in the Control Panel in ";
        printRoomCode(panelRoom);
        cout << "." << endl;
        return false;
    }
    inventory[FUSE]--;
    fuseInstalled = true;
    cout << "You put the fuse in the Control Panel. Lift 2 has power now!" << endl;
    addScore(20);
    return true;
}

bool rescuePassenger()
{
    if (currentRoom != passengerRoom || passengerRescued)
    {
        cout << "There is nobody here who needs the Medical Kit." << endl;
        return false;
    }
    inventory[MEDKIT]--;
    passengerRescued = true;
    cout << "You treat the passenger's wounds. The passenger is rescued!" << endl;
    addScore(100);
    return true;
}

bool secureCat()
{
    if (currentRoom != catRoom || catSecured)
    {
        cout << "There is no cat here." << endl;
        return false;
    }
    inventory[CARRIER]--;
    catSecured = true;
    cout << "You gently put the cat in the carrier. The cat is safe!" << endl;
    addScore(100);
    return true;
}

bool boardTrain()
{
    if (currentRoom != trainRoom)
    {
        cout << "The train is in ";
        printRoomCode(trainRoom);
        cout << "." << endl;
        return false;
    }
    if (!passengerRescued || !catSecured)
    {
        cout << "You can't leave yet! ";
        if (!passengerRescued)
            cout << "The passenger still needs help. ";
        if (!catSecured)
            cout << "The cat is still in the building.";
        cout << endl;
        return false;
    }
    trainBoarded = true;
    cout << "You start the train with the Train Key and everyone gets on board!" << endl;
    addScore(100);
    cout << "Full mission bonus!";
    addScore(100);
    return true;
}

void cabinetMenu()
{
    if (currentRoom != cabinetRoom)
    {
        cout << "There is no cabinet here." << endl;
        return;
    }
    if (cabinetOpen)
    {
        cout << "The cabinet is already open." << endl;
        return;
    }
    if (!clueFound[0] || !clueFound[1] || !clueFound[2])
    {
        cout << "You don't know the full code yet. Find all 3 clue digits first." << endl;
        return;
    }

    cout << "Enter the 3 digit code (0 to go back): ";
    int code = readNumber(0, 999);
    if (code == 0)
        return;

    int correct = clueDigit[0] * 100 + clueDigit[1] * 10 + clueDigit[2];
    if (code != correct)
    {
        cout << "Wrong code. The cabinet stays locked." << endl;
        return;
    }

    cabinetOpen = true;
    changeResources(-1, -1);
    cout << "Click! The cabinet opens." << endl;
    addScore(30);
    cout << "You take the Train Key.";
    inventory[TRAINKEY]++;
    addScore(10);
    addHistory(ACT_CABINET);
}
