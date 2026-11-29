// logger.cpp
// History, save / load and the game summary file

#include <iostream>
#include <fstream>
#include <cstring>
#include "logger.h"
#include "util.h"
#include "level.h"
using namespace std;

void addHistory(int action)
{
    totalActions++;
    if (histCount < MAX_HISTORY)
    {
        histAction[histCount] = action;
        histRoom[histCount] = currentRoom;
        histEnergy[histCount] = energy;
        histTime[histCount] = timeLeft;
        histCount++;
    }
}

bool saveGame(const char fileName[])
{
    ofstream file(fileName);
    if (!file)
    {
        cout << "Could not create the save file." << endl;
        return false;
    }

    file << "LAST_TRAIN_SAVE" << endl;
    file << "ROOM " << currentRoom << endl;
    file << "ENERGY " << energy << endl;
    file << "TIME " << timeLeft << endl;
    file << "SCORE " << score << endl;
    file << "TRIPS " << emergencyTrips << endl;
    file << "ACTIONS " << totalActions << endl;
    file << "CLUES " << clueFound[0] << " " << clueFound[1] << " " << clueFound[2] << endl;
    file << "FLAGS " << fuseInstalled << " " << cabinetOpen << " " << passengerRescued << " "
         << catSecured << " " << keyScored << " " << passScored << endl;

    file << "INVENTORY";
    for (int i = 0; i < ITEM_COUNT; i++)
        file << " " << inventory[i];
    file << endl;

    file << "ROOMS" << endl;
    for (int r = 0; r < TOTAL_ROOMS; r++)
    {
        for (int i = 0; i < ITEM_COUNT; i++)
            file << countItems(r, i) << " ";
        file << endl;
    }

    file.close();
    cout << "Game saved to " << fileName << endl;
    return true;
}

bool loadGame(const char fileName[])
{
    ifstream file(fileName);
    if (!file)
    {
        cout << "No save file found (" << fileName << ")." << endl;
        return false;
    }

    // read everything into temp variables first,
    // so if the file is broken the current game is not messed up
    char word[50];
    int room, e, t, s, trips, actions;
    bool clues[3];
    bool flags[6];
    int tempInv[ITEM_COUNT];
    int tempRooms[TOTAL_ROOMS][ITEM_COUNT];

    file >> word;
    if (file.fail() || strcmp(word, "LAST_TRAIN_SAVE") != 0)
    {
        cout << "That is not a valid save file." << endl;
        return false;
    }

    file >> word >> room;
    file >> word >> e;
    file >> word >> t;
    file >> word >> s;
    file >> word >> trips;
    file >> word >> actions;
    file >> word >> clues[0] >> clues[1] >> clues[2];
    file >> word;
    for (int i = 0; i < 6; i++)
        file >> flags[i];
    file >> word;
    for (int i = 0; i < ITEM_COUNT; i++)
        file >> tempInv[i];
    file >> word;
    for (int r = 0; r < TOTAL_ROOMS; r++)
        for (int i = 0; i < ITEM_COUNT; i++)
            file >> tempRooms[r][i];

    if (file.fail())
    {
        cout << "Save file is broken or incomplete. Load cancelled." << endl;
        return false;
    }
    file.close();

    if (room < 0 || room >= TOTAL_ROOMS || e <= 0 || e > maxEnergy || t <= 0 || t > maxTime
        || trips < 0 || trips > 3 || s < 0 || s > 520)
    {
        cout << "Save file has impossible values. Load cancelled." << endl;
        return false;
    }

    // everything is fine, copy into the real game
    currentRoom = room;
    energy = e;
    timeLeft = t;
    score = s;
    emergencyTrips = trips;
    for (int k = 0; k < 3; k++)
        clueFound[k] = clues[k];
    fuseInstalled = flags[0];
    cabinetOpen = flags[1];
    passengerRescued = flags[2];
    catSecured = flags[3];
    keyScored = flags[4];
    passScored = flags[5];
    trainBoarded = false;
    for (int i = 0; i < ITEM_COUNT; i++)
        inventory[i] = tempInv[i];
    for (int r = 0; r < TOTAL_ROOMS; r++)
        for (int i = 0; i < ITEM_COUNT; i++)
            setItems(r, i, tempRooms[r][i]);

    histCount = 0;
    totalActions = actions;
    addHistory(ACT_LOAD);
    totalActions = actions;   // loading is not an action

    cout << "Game loaded from " << fileName << endl;
    return true;
}

// result: 1 = victory, 2 = out of energy, 3 = out of time, 4 = quit
void writeSummary(const char fileName[], int result)
{
    ofstream file(fileName);
    if (!file)
    {
        cout << "Could not write " << fileName << endl;
        return;
    }

    file << "========== THE LAST TRAIN - GAME SUMMARY ==========" << endl;
    file << "Result: ";
    if (result == 1)
        file << "VICTORY - everyone escaped on the last train" << endl;
    else if (result == 2)
        file << "DEFEAT - ran out of energy" << endl;
    else if (result == 3)
        file << "DEFEAT - ran out of time" << endl;
    else
        file << "QUIT - player left the game" << endl;

    file << "Final score: " << score << " / 520" << endl;
    file << "Energy left: " << energy << endl;
    file << "Time left: " << timeLeft << endl;
    file << "Final room: F" << floorOf(currentRoom) << "-R" << roomOf(currentRoom) << endl;
    file << "Total actions: " << totalActions << endl;
    file << endl;

    file << "Objectives:" << endl;
    file << (keyScored ? "[X]" : "[ ]") << " Master Key collected (+10)" << endl;
    for (int k = 0; k < 3; k++)
        file << (clueFound[k] ? "[X]" : "[ ]") << " Clue digit " << clueDigit[k] << " found (+10)" << endl;
    file << (cabinetOpen ? "[X]" : "[ ]") << " Cabinet unlocked (+30)" << endl;
    file << (cabinetOpen ? "[X]" : "[ ]") << " Train Key acquired (+10)" << endl;
    file << (passengerRescued ? "[X]" : "[ ]") << " Passenger rescued (+100)" << endl;
    file << (catSecured ? "[X]" : "[ ]") << " Cat secured (+100)" << endl;
    file << (fuseInstalled ? "[X]" : "[ ]") << " Fuse installed (+20)" << endl;
    file << (passScored ? "[X]" : "[ ]") << " Lift Pass collected (+20)" << endl;
    file << (trainBoarded ? "[X]" : "[ ]") << " Train boarded (+100)" << endl;
    file << (trainBoarded ? "[X]" : "[ ]") << " Full mission bonus (+100)" << endl;
    file << endl;

    file << "Inventory at the end:";
    bool empty = true;
    for (int i = 0; i < ITEM_COUNT; i++)
    {
        if (inventory[i] > 0)
        {
            file << " [" << itemName[i] << "]";
            empty = false;
        }
    }
    if (empty)
        file << " empty";
    file << endl << endl;

    file << "Session audit (step, action, room, energy, time):" << endl;
    for (int i = 0; i < histCount; i++)
    {
        file << i << ". " << actionName[histAction[i]]
             << " -> F" << floorOf(histRoom[i]) << "-R" << roomOf(histRoom[i])
             << "  E=" << histEnergy[i] << "  T=" << histTime[i] << endl;
    }
    file.close();

    cout << "Summary written to " << fileName << endl;
}
