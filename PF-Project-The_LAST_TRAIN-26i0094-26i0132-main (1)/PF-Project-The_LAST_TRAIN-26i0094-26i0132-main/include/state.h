#ifndef STATE_H
#define STATE_H

#include "config.h"

// ------------------------------------------------------------
//  state.h
//  The game variables are shared by all the .cpp files.
//  "extern" means: this variable is made in another file
//  (main_core.cpp), we are only telling the compiler it exists.
// ------------------------------------------------------------

// names and symbols
extern char itemSymbol[ITEM_COUNT];
extern char itemName[ITEM_COUNT][30];
extern char roomName[TOTAL_ROOMS][30];
extern char actionName[9][25];

// building connections
extern int conn[TOTAL_ROOMS][TOTAL_ROOMS];
extern int lift1Stops[4];
extern int lift2Stops[3];

// player state
extern int currentRoom;
extern int energy;
extern int timeLeft;
extern int score;
extern int emergencyTrips;

extern int startEnergy;
extern int startTime;
extern int maxEnergy;
extern int maxTime;

extern bool clueFound[3];
extern bool fuseInstalled;
extern bool cabinetOpen;
extern bool passengerRescued;
extern bool catSecured;
extern bool trainBoarded;
extern bool keyScored;
extern bool passScored;

// dynamic arrays
extern int* inventory;      // 1D: inventory[item]
extern int*** roomItems;    // 3D: roomItems[floor][room][item]
extern char** mapLines;     // 2D: one row for each line of building.txt
extern int mapLineCount;
extern bool mapLoaded;

// fixed things in the building
extern int catRoom;
extern int passengerRoom;
extern int panelRoom;
extern int cabinetRoom;
extern int trainRoom;
extern int clueRoom[3];
extern int clueDigit[3];

// where each room is drawn on the map
extern int roomLine[TOTAL_ROOMS];
extern int roomStartCol[TOTAL_ROOMS];

// history for the summary file
extern int histAction[MAX_HISTORY];
extern int histRoom[MAX_HISTORY];
extern int histEnergy[MAX_HISTORY];
extern int histTime[MAX_HISTORY];
extern int histCount;
extern int totalActions;

// folder where the data files are (like "data/")
extern char dataFolder[MAX_PATH];
extern char outFolder[MAX_PATH];    // where savegame.txt and game_summary.txt go

#endif
