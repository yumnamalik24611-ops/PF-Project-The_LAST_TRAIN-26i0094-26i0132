#ifndef CONFIG_H
#define CONFIG_H

// ------------------------------------------------------------
//  config.h
//  All the fixed numbers of the game in one place
// ------------------------------------------------------------

// building size
const int FLOORS = 5;
const int ROOMS_PER_FLOOR = 4;
const int TOTAL_ROOMS = 20;

// array sizes
const int ITEM_COUNT = 10;
const int MAX_LINE = 200;
const int MAX_HISTORY = 500;
const int MAX_PATH = 100;

// item numbers (used as index in the arrays)
const int KEY = 0;
const int PACK = 1;
const int TOOLKIT = 2;
const int FUSE = 3;
const int PASS = 4;
const int MEDKIT = 5;
const int CARD = 6;
const int CARRIER = 7;
const int TOKEN = 8;
const int TRAINKEY = 9;

// types of connection between two rooms
const int NONE = 0;
const int DOOR = 1;
const int WINDOW = 2;
const int LOCKED = 3;
const int STAIRS = 4;
const int WALL = 5;

// action numbers for the history / summary
const int ACT_START = 0;
const int ACT_MOVE = 1;
const int ACT_WINDOW = 2;
const int ACT_LIFT = 3;
const int ACT_INSPECT = 4;
const int ACT_PICKUP = 5;
const int ACT_USE = 6;
const int ACT_CABINET = 7;
const int ACT_LOAD = 8;

// how the game ended
const int STILL_PLAYING = 0;
const int RESULT_WIN = 1;
const int RESULT_NO_ENERGY = 2;
const int RESULT_NO_TIME = 3;
const int RESULT_QUIT = 4;

// file names (they are inside the data folder)
const char BUILDING_FILE[] = "building.txt";
const char INITIAL_FILE[] = "initial-state.txt";
const char SAVE_FILE[] = "savegame.txt";
const char SUMMARY_FILE[] = "game_summary.txt";

#endif
