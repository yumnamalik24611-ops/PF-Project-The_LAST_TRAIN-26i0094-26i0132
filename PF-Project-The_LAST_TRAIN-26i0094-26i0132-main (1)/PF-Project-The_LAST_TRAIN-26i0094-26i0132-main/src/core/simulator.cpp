// simulator.cpp
// The game loop and the actions picked from the menu

#include <iostream>
#include <fstream>
#include <cstring>
#include "simulator.h"
#include "util.h"
#include "level.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
using namespace std;

void inspectRoom()
{
    changeResources(-1, -1);
    addHistory(ACT_INSPECT);

    cout << endl << "You search ";
    printRoomCode(currentRoom);
    cout << " carefully..." << endl;

    bool foundSomething = false;

    for (int i = 0; i < ITEM_COUNT; i++)
    {
        int amount = countItems(currentRoom, i);
        if (amount > 0)
        {
            cout << " - " << itemName[i];
            if (amount > 1)
                cout << " x" << amount;
            cout << endl;
            foundSomething = true;
        }
    }

    for (int k = 0; k < 3; k++)
    {
        if (clueRoom[k] == currentRoom)
        {
            foundSomething = true;
            if (!clueFound[k])
            {
                clueFound[k] = true;
                cout << " - You found a clue digit written on the wall: " << clueDigit[k] << endl;
                addScore(10);
            }
            else
                cout << " - Clue digit " << clueDigit[k] << " (already found)" << endl;
        }
    }

    if (currentRoom == catRoom && !catSecured)
    {
        cout << " - A scared cat is hiding here. You need a Cat Carrier." << endl;
        foundSomething = true;
    }
    if (currentRoom == passengerRoom && !passengerRescued)
    {
        cout << " - An injured passenger! You need a Medical Kit." << endl;
        foundSomething = true;
    }
    if (currentRoom == panelRoom)
    {
        if (fuseInstalled)
            cout << " - Control Panel (fuse installed, Lift 2 has power)" << endl;
        else
            cout << " - Control Panel with an empty fuse slot" << endl;
        foundSomething = true;
    }
    if (currentRoom == cabinetRoom && !cabinetOpen)
    {
        cout << " - A locked cabinet with a 3 digit code" << endl;
        foundSomething = true;
    }
    if (currentRoom == trainRoom)
    {
        cout << " - The last train is waiting here" << endl;
        foundSomething = true;
    }

    if (!foundSomething)
        cout << " Nothing useful here." << endl;
}

void pickUpMenu()
{
    int options[ITEM_COUNT];
    int n = 0;

    for (int i = 0; i < ITEM_COUNT; i++)
        if (countItems(currentRoom, i) > 0)
            options[n++] = i;

    if (n == 0)
    {
        cout << "There is nothing to pick up here." << endl;
        return;
    }

    cout << endl << "Pick up what?" << endl;
    for (int k = 0; k < n; k++)
        cout << " " << k + 1 << ". " << itemName[options[k]] << endl;
    cout << " 0. Back" << endl << "Choice: ";

    int choice = readNumber(0, n);
    if (choice == 0)
        return;

    int item = options[choice - 1];
    setItems(currentRoom, item, countItems(currentRoom, item) - 1);
    changeResources(-1, -1);

    cout << "You picked up the " << itemName[item] << "." << endl;

    // some items are used straight away
    if (item == PACK)
    {
        changeResources(25, 0);
        cout << "  Energy +25" << endl;
    }
    else if (item == TOOLKIT)
    {
        changeResources(15, 0);
        cout << "  Energy +15" << endl;
    }
    else if (item == TOKEN)
    {
        changeResources(0, 15);
        cout << "  Time +15" << endl;
    }
    else
    {
        inventory[item]++;
        if (item == KEY && !keyScored)
        {
            keyScored = true;
            addScore(10);
        }
        if (item == PASS && !passScored)
        {
            passScored = true;
            addScore(20);
        }
    }
    addHistory(ACT_PICKUP);
}

void useItemMenu()
{
    int options[ITEM_COUNT];
    int n = 0;

    for (int i = 0; i < ITEM_COUNT; i++)
        if (inventory[i] > 0)
            options[n++] = i;

    if (n == 0)
    {
        cout << "Your inventory is empty." << endl;
        return;
    }

    cout << endl << "Use which item?" << endl;
    for (int k = 0; k < n; k++)
        cout << " " << k + 1 << ". " << itemName[options[k]] << endl;
    cout << " 0. Back" << endl << "Choice: ";

    int choice = readNumber(0, n);
    if (choice == 0)
        return;

    int item = options[choice - 1];

    // each puzzle item has its own function in switches.cpp
    // they return true only if the item was really used
    bool used = false;
    switch (item)
    {
    case FUSE:
        used = installFuse();
        break;
    case MEDKIT:
        used = rescuePassenger();
        break;
    case CARRIER:
        used = secureCat();
        break;
    case TRAINKEY:
        used = boardTrain();
        break;
    case KEY:
        cout << "The Master Key is used by walking through the locked door." << endl;
        break;
    case PASS:
        cout << "The Lift Pass is used automatically in Lift 2." << endl;
        break;
    case CARD:
        cout << "The card is used automatically in Lift 2 when it has no power." << endl;
        break;
    default:
        cout << "You can't use that here." << endl;
        break;
    }

    if (used)
    {
        changeResources(-1, -1);
        addHistory(ACT_USE);
    }
}
// shows the first menu. returns true if a game was started or loaded,
// false if the player chose exit
bool mainMenu()
{
    char savePath[MAX_PATH];
    makeOutPath(savePath, SAVE_FILE);

    while (true)
    {
        cout << endl;
        cout << "1. New game" << endl;
        cout << "2. Load saved game" << endl;
        cout << "3. How to play" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";
        int choice = readNumber(0, 3);

        switch (choice)
        {
        case 1:
        {
            cout << endl << "Choose your starting room on Floor 1:" << endl;
            for (int r = 1; r <= 4; r++)
                cout << " " << r << ". F1-R" << r << " " << roomName[roomIndex(1, r)] << endl;
            cout << " 0. Back" << endl << "Choice: ";
            int start = readNumber(0, 4);
            if (start != 0)
            {
                newGame(roomIndex(1, start));
                return true;
            }
            break;
        }
        case 2:
            newGame(0);   // reset first so nothing old stays
            if (loadGame(savePath))
                return true;
            break;
        case 3:
            showHelp();
            break;
        case 0:
            return false;
        }
    }
}

// the main game loop, keeps going until the game ends
// returns how the game ended (RESULT_WIN, RESULT_NO_ENERGY ...)
int runGame()
{
    char savePath[MAX_PATH];
    makeOutPath(savePath, SAVE_FILE);

    int result = STILL_PLAYING;
    while (result == STILL_PLAYING)
    {
        showStatus();
        showGameMenu();
        int choice = readNumber(0, 10);

        switch (choice)
        {
        case 1:
            moveMenu();
            break;
        case 2:
            liftMenu();
            break;
        case 3:
            inspectRoom();
            break;
        case 4:
            pickUpMenu();
            break;
        case 5:
            useItemMenu();
            break;
        case 6:
            cabinetMenu();
            break;
        case 7:
            showMap();
            break;
        case 8:
            showObjectives();
            break;
        case 9:
            saveGame(savePath);
            break;
        case 10:
            loadGame(savePath);
            break;
        case 0:
        {
            cout << "Save before quitting? (1 = yes, 0 = no): ";
            int ans = readNumber(0, 1);
            if (ans == 1)
                saveGame(savePath);
            result = RESULT_QUIT;
            break;
        }
        }

        // check win / lose after every action
        if (result == STILL_PLAYING)
        {
            if (trainBoarded)
                result = RESULT_WIN;
            else if (energy <= 0)
                result = RESULT_NO_ENERGY;
            else if (timeLeft <= 0)
                result = RESULT_NO_TIME;
        }
    }
    return result;
}

void showEnding(int result)
{
    cout << endl << "==========================================" << endl;
    if (result == RESULT_WIN)
        cout << "  VICTORY! The last train leaves with everyone on board." << endl;
    else if (result == RESULT_NO_ENERGY)
        cout << "  MISSION FAILED - you ran out of energy." << endl;
    else if (result == RESULT_NO_TIME)
        cout << "  MISSION FAILED - you ran out of time." << endl;
    else
        cout << "  You left the game." << endl;
    cout << "  Final score: " << score << " / 520" << endl;
    cout << "==========================================" << endl;
}
