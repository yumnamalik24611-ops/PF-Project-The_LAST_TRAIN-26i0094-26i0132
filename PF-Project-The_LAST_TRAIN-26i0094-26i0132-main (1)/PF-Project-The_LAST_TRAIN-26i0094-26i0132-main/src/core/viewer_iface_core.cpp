// viewer_iface_core.cpp
// Everything that prints the game on the screen

#include <iostream>
#include <fstream>
#include <cstring>
#include "viewer_iface.h"
#include "util.h"
#include "level.h"
using namespace std;

void showStatus()
{
    cout << endl;
    cout << "==================================================" << endl;
    cout << " Room: ";
    printRoomCode(currentRoom);
    cout << " (" << roomName[currentRoom] << ")" << endl;
    cout << " Energy: " << energy << "/" << maxEnergy
         << "   Time: " << timeLeft << "/" << maxTime
         << "   Score: " << score << endl;

    cout << " Inventory: ";
    bool empty = true;
    for (int i = 0; i < ITEM_COUNT; i++)
    {
        if (inventory[i] > 0)
        {
            cout << "[" << itemName[i] << "] ";
            empty = false;
        }
    }
    if (catSecured)
    {
        cout << "[Cat in carrier] ";
        empty = false;
    }
    if (empty)
        cout << "empty";
    cout << endl;

    if (inventory[CARD] > 0 && !fuseInstalled)
        cout << " Emergency lift trips left: " << emergencyTrips << endl;
    cout << "==================================================" << endl;
}

void showGameMenu()
{
    cout << " 1. Move (door / window / stairs)" << endl;
    cout << " 2. Use lift" << endl;
    cout << " 3. Inspect room" << endl;
    cout << " 4. Pick up item" << endl;
    cout << " 5. Use item" << endl;
    cout << " 6. Open cabinet (enter code)" << endl;
    cout << " 7. Show map" << endl;
    cout << " 8. Show objectives" << endl;
    cout << " 9. Save game" << endl;
    cout << "10. Load game" << endl;
    cout << " 0. Quit" << endl;
    cout << "Choice: ";
}

void showHelp()
{
    cout << endl;
    cout << "------------------ HOW TO PLAY ------------------" << endl;
    cout << "Rescue the injured passenger and the cat, find the 3 clue" << endl;
    cout << "digits, open the cabinet to get the Train Key and board the" << endl;
    cout << "train in F5-R2. If Energy or Time hits 0 you lose." << endl;
    cout << endl;
    cout << "Costs:  door/stairs -2E -1T   window -3E -2T   lift -4E -3T" << endl;
    cout << "        inspect -1E -1T   pick up -1E -1T   use item -1E -1T" << endl;
    cout << "Bonus:  Energy Pack +25E   Toolkit +15E   Observation Token +15T" << endl;
    cout << "Wrong or invalid actions do not cost anything." << endl;
    cout << endl;
    cout << "Lift 1 goes between floors 1 and 2 (rooms R2 and R3)." << endl;
    cout << "Lift 2 stops at F2-R4, F4-R4 and F5-R4. It needs the Fuse" << endl;
    cout << "installed in the Control Room AND the Lift Pass. Before that" << endl;
    cout << "the Emergency Access Card gives 3 emergency trips." << endl;
    cout << "-------------------------------------------------" << endl;
}

// puts the current contents of room r onto a copy of its map line
void drawRoom(char line[], int r)
{
    int start = roomStartCol[r];
    int len = strlen(line);

    // clear the inside of the room
    for (int c = start; c < start + 11 && c < len; c++)
        line[c] = ' ';

    char symbols[15];
    int n = 0;

    if (r == currentRoom)
        symbols[n++] = 'P';
    for (int i = 0; i < ITEM_COUNT; i++)
        if (countItems(r, i) > 0 && n < 14)
            symbols[n++] = itemSymbol[i];
    if (r == catRoom && !catSecured && n < 14)
        symbols[n++] = '~';
    if (r == passengerRoom && !passengerRescued && n < 14)
        symbols[n++] = '!';
    if (r == panelRoom && n < 14)
        symbols[n++] = ';';
    if (r == cabinetRoom && !cabinetOpen && n < 14)
        symbols[n++] = '^';
    for (int k = 0; k < 3; k++)
        if (r == clueRoom[k] && !clueFound[k] && n < 14)
            symbols[n++] = '?';   // clue not found yet

    // write them with a space between
    int pos = start + 1;
    for (int k = 0; k < n; k++)
    {
        if (pos < start + 11 && pos < len)
            line[pos] = symbols[k];
        pos = pos + 2;
    }
}

void showMap()
{
    if (!mapLoaded)
    {
        cout << "Map file was not loaded, cannot show map." << endl;
        return;
    }

    cout << endl;
    char temp[MAX_LINE];
    for (int i = 0; i < mapLineCount; i++)
    {
        strcpy(temp, mapLines[i]);
        for (int r = 0; r < TOTAL_ROOMS; r++)
            if (roomLine[r] == i)
                drawRoom(temp, r);
        cout << temp << endl;

        if (i > 0 && mapLines[i][0] == '\0')   // stop after the map part (first empty line)
            break;
    }
    cout << "P = you   ? = clue not found yet" << endl;
}

void showObjectives()
{
    cout << endl << "------------- OBJECTIVES -------------" << endl;
    cout << (keyScored ? "[X]" : "[ ]") << " Get the Master Key" << endl;
    for (int k = 0; k < 3; k++)
    {
        cout << (clueFound[k] ? "[X]" : "[ ]") << " Find clue digit " << k + 1;
        if (clueFound[k])
            cout << " (it is " << clueDigit[k] << ")";
        cout << endl;
    }
    cout << (fuseInstalled ? "[X]" : "[ ]") << " Install the Fuse in the Control Panel" << endl;
    cout << (passScored ? "[X]" : "[ ]") << " Get the Lift Pass" << endl;
    cout << (cabinetOpen ? "[X]" : "[ ]") << " Open the cabinet and get the Train Key" << endl;
    cout << (passengerRescued ? "[X]" : "[ ]") << " Rescue the passenger" << endl;
    cout << (catSecured ? "[X]" : "[ ]") << " Secure the cat" << endl;
    cout << (trainBoarded ? "[X]" : "[ ]") << " Board the train" << endl;
    cout << "--------------------------------------" << endl;
}
