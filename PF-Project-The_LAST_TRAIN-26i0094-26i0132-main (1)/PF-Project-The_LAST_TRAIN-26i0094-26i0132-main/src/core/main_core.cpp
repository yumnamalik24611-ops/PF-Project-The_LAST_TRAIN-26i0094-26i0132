// ============================================================
//  THE LAST TRAIN
//  CS-1002 Programming Fundamentals - Semester Project
//
//  main_core.cpp
//  All the game variables are made here (state.h only says
//  they exist). main() just sets things up and starts the game.
//
//  Only uses things from our course outline:
//  if/else, switch, loops, functions (by value / by reference),
//  1D / 2D / char arrays, pointers, new/delete (1D, 2D, 3D)
//  and file handling. No classes, no structs, no vectors.
// ============================================================

#include <iostream>
#include "state.h"
#include "util.h"
#include "level.h"
#include "logger.h"
#include "viewer_iface.h"
#include "simulator.h"
using namespace std;

// ---------------- names and symbols ----------------
char itemSymbol[ITEM_COUNT] = {'<', ')', '\\', '*', '(', '%', '$', '@', '&', 'T'};

char itemName[ITEM_COUNT][30] = {
    "Master Key", "Energy Pack", "Emergency Toolkit", "Fuse", "Lift Pass",
    "Medical Kit", "Emergency Access Card", "Cat Carrier", "Observation Token", "Train Key"
};

// room number = (floor-1)*4 + (room-1), so F1-R1 is 0 and F5-R4 is 19
char roomName[TOTAL_ROOMS][30] = {
    "Entrance Lobby", "Reception", "Waiting Area", "Utility Room",
    "Lounge", "Archive", "Lab", "Meeting Room",
    "Stairwell Annex", "Security Vestibule", "Animal Room", "Control Room",
    "First Aid Station", "Medical Room", "Maintenance Corridor", "Office",
    "Security Room", "Train Boarding Platform", "Storage Room", "Observation Deck"
};


// ---------------- building ----------------
int conn[TOTAL_ROOMS][TOTAL_ROOMS];   // conn[a][b] = how room a connects to room b

// lift stops
int lift1Stops[4];
int lift2Stops[3];

// ---------------- game state ----------------
int currentRoom = 0;
int energy = 100;
int timeLeft = 100;
int score = 0;
int emergencyTrips = 3;

int startEnergy = 100;
int startTime = 100;
int maxEnergy = 100;
int maxTime = 100;

bool clueFound[3];
bool fuseInstalled = false;
bool cabinetOpen = false;
bool passengerRescued = false;
bool catSecured = false;
bool trainBoarded = false;
bool keyScored = false;     // so we dont give master key points twice
bool passScored = false;    // same for lift pass

int* inventory = NULL;      // dynamic 1D array, inventory[item] = how many we have
int*** roomItems = NULL;    // dynamic 3D array, roomItems[floor][room][item] = how many in that room

// fixed things in the building (found from the map file)
int catRoom, passengerRoom, panelRoom, cabinetRoom, trainRoom;
int clueRoom[3];
int clueDigit[3];

// map stuff
char** mapLines = NULL;     // dynamic 2D char array, one row per line of building.txt
int mapLineCount = 0;
bool mapLoaded = false;
int roomLine[TOTAL_ROOMS];      // which line of the map shows what is inside the room
int roomStartCol[TOTAL_ROOMS];  // where the room starts on that line

// ---------------- history for the summary ----------------
char actionName[9][25] = {
    "Start", "Move (door/stairs)", "Window", "Lift", "Inspect",
    "Pick up", "Use item", "Open cabinet", "Loaded save"
};

int histAction[MAX_HISTORY];
int histRoom[MAX_HISTORY];
int histEnergy[MAX_HISTORY];
int histTime[MAX_HISTORY];
int histCount = 0;
int totalActions = 0;

char dataFolder[MAX_PATH] = "data/";
char outFolder[MAX_PATH] = "out/";

// ============================================================
//                          main
// ============================================================

int main()
{
    allocateMemory();
    setupConnections();
    setDefaultEntities();
    setDefaultItems();

    char path[MAX_PATH];

    // find the data folder and read the map
    if (findDataFolder())
    {
        makePath(path, BUILDING_FILE);
        mapLoaded = loadBuilding(path);
    }
    if (!mapLoaded)
    {
        cout << "Warning: data/building.txt is missing or broken." << endl;
        cout << "The game will still work but the map cannot be shown." << endl;
        setDefaultEntities();
        setDefaultItems();
    }

    makePath(path, INITIAL_FILE);
    loadInitialState(path);

    cout << "==========================================" << endl;
    cout << "            THE LAST TRAIN" << endl;
    cout << "==========================================" << endl;

    if (mainMenu())
    {
        int result = runGame();
        showEnding(result);

        makeOutPath(path, SUMMARY_FILE);
        writeSummary(path, result);
    }

    freeMemory();
    cout << "Goodbye!" << endl;
    return 0;
}
