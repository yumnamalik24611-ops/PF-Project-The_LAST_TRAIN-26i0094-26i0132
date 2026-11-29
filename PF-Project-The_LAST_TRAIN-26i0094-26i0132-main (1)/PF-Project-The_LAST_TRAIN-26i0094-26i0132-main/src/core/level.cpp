// level.cpp
// Loading the building, the starting values and the memory

#include <iostream>
#include <fstream>
#include <cstring>
#include "level.h"
#include "util.h"
#include "logger.h"
using namespace std;

void allocateMemory()
{
    inventory = new int[ITEM_COUNT];
    for (int i = 0; i < ITEM_COUNT; i++)
        inventory[i] = 0;

    // 3D array: floors -> rooms -> items
    roomItems = new int**[FLOORS];
    for (int f = 0; f < FLOORS; f++)
    {
        roomItems[f] = new int*[ROOMS_PER_FLOOR];
        for (int r = 0; r < ROOMS_PER_FLOOR; r++)
        {
            roomItems[f][r] = new int[ITEM_COUNT];
            for (int i = 0; i < ITEM_COUNT; i++)
                roomItems[f][r][i] = 0;
        }
    }
}

void freeMemory()
{
    delete[] inventory;
    inventory = NULL;

    if (roomItems != NULL)
    {
        for (int f = 0; f < FLOORS; f++)
        {
            for (int r = 0; r < ROOMS_PER_FLOOR; r++)
                delete[] roomItems[f][r];
            delete[] roomItems[f];
        }
        delete[] roomItems;
        roomItems = NULL;
    }

    if (mapLines != NULL)
    {
        for (int i = 0; i < mapLineCount; i++)
            delete[] mapLines[i];
        delete[] mapLines;
        mapLines = NULL;
    }
}

void connect(int a, int b, int type)
{
    conn[a][b] = type;
    conn[b][a] = type;
}

void setupConnections()
{
    for (int i = 0; i < TOTAL_ROOMS; i++)
        for (int j = 0; j < TOTAL_ROOMS; j++)
            conn[i][j] = NONE;

    // doors
    connect(roomIndex(1, 3), roomIndex(1, 4), DOOR);
    connect(roomIndex(2, 1), roomIndex(2, 2), DOOR);
    connect(roomIndex(2, 3), roomIndex(2, 4), DOOR);
    connect(roomIndex(4, 3), roomIndex(4, 4), DOOR);
    connect(roomIndex(5, 1), roomIndex(5, 2), DOOR);
    connect(roomIndex(5, 2), roomIndex(5, 3), DOOR);
    connect(roomIndex(3, 3), roomIndex(3, 4), DOOR);

    // locked door (needs master key)
    connect(roomIndex(3, 1), roomIndex(3, 2), LOCKED);

    // windows
    connect(roomIndex(1, 1), roomIndex(1, 2), WINDOW);
    connect(roomIndex(3, 2), roomIndex(3, 3), WINDOW);
    connect(roomIndex(4, 1), roomIndex(4, 2), WINDOW);
    connect(roomIndex(5, 3), roomIndex(5, 4), WINDOW);

    // wall (only so we can tell the player)
    connect(roomIndex(4, 2), roomIndex(4, 3), WALL);

    // stairs
    connect(roomIndex(1, 1), roomIndex(2, 1), STAIRS);
    connect(roomIndex(2, 1), roomIndex(3, 1), STAIRS);
    connect(roomIndex(4, 1), roomIndex(5, 1), STAIRS);

    // lifts
    lift1Stops[0] = roomIndex(1, 2);
    lift1Stops[1] = roomIndex(1, 3);
    lift1Stops[2] = roomIndex(2, 2);
    lift1Stops[3] = roomIndex(2, 3);

    lift2Stops[0] = roomIndex(2, 4);
    lift2Stops[1] = roomIndex(4, 4);
    lift2Stops[2] = roomIndex(5, 4);
}

int countItems(int r, int item)
{
    return roomItems[floorOf(r) - 1][roomOf(r) - 1][item];
}

void setItems(int r, int item, int amount)
{
    roomItems[floorOf(r) - 1][roomOf(r) - 1][item] = amount;
}

// used if building.txt is missing or something is not found in it
void setDefaultEntities()
{
    catRoom = roomIndex(3, 3);
    passengerRoom = roomIndex(4, 1);
    panelRoom = roomIndex(3, 4);
    cabinetRoom = roomIndex(5, 1);
    trainRoom = roomIndex(5, 2);

    clueRoom[0] = roomIndex(3, 2);
    clueRoom[1] = roomIndex(4, 3);
    clueRoom[2] = roomIndex(5, 1);
    clueDigit[0] = 4;
    clueDigit[1] = 2;
    clueDigit[2] = 7;
}

void setDefaultItems()
{
    for (int r = 0; r < TOTAL_ROOMS; r++)
        for (int i = 0; i < ITEM_COUNT; i++)
            setItems(r, i, 0);

    setItems(roomIndex(1, 2), KEY, 1);
    setItems(roomIndex(1, 4), PACK, 2);
    setItems(roomIndex(2, 3), TOOLKIT, 1);
    setItems(roomIndex(3, 2), FUSE, 1);
    setItems(roomIndex(3, 4), PASS, 1);
    setItems(roomIndex(4, 2), MEDKIT, 1);
    setItems(roomIndex(4, 2), CARD, 1);
    setItems(roomIndex(5, 3), CARRIER, 1);
    setItems(roomIndex(5, 4), TOKEN, 1);
}

// reads building.txt into mapLines and finds where every item is
bool loadBuilding(const char fileName[])
{
    ifstream file(fileName);
    if (!file)
        return false;

    // first count the lines so we know how much memory we need
    char buffer[MAX_LINE];
    int count = 0;
    while (file.getline(buffer, MAX_LINE))
        count++;
    file.close();

    if (count == 0)
        return false;

    mapLineCount = count;
    mapLines = new char*[mapLineCount];
    for (int i = 0; i < mapLineCount; i++)
        mapLines[i] = new char[MAX_LINE];

    // now read again and store each line
    ifstream file2(fileName);
    for (int i = 0; i < mapLineCount; i++)
    {
        file2.getline(mapLines[i], MAX_LINE);
        int len = strlen(mapLines[i]);
        if (len > 0 && mapLines[i][len - 1] == '\r')   // windows line ending
            mapLines[i][len - 1] = '\0';
    }
    file2.close();

    // find each room label like "F3-R2", the line under it has the room contents
    for (int r = 0; r < TOTAL_ROOMS; r++)
    {
        char label[6];
        label[0] = 'F';
        label[1] = '0' + floorOf(r);
        label[2] = '-';
        label[3] = 'R';
        label[4] = '0' + roomOf(r);
        label[5] = '\0';

        roomLine[r] = -1;
        for (int i = 0; i < mapLineCount - 1; i++)
        {
            int col = findWord(mapLines[i], label);
            if (col != -1)
            {
                roomLine[r] = i + 1;
                roomStartCol[r] = col - 1;
                break;
            }
        }
        if (roomLine[r] == -1)
            return false;   // map is broken
    }

    // set everything to "not found" first
    catRoom = passengerRoom = panelRoom = cabinetRoom = -1;
    trainRoom = roomIndex(5, 2);
    int cluesSeen = 0;
    for (int r = 0; r < TOTAL_ROOMS; r++)
        for (int i = 0; i < ITEM_COUNT; i++)
            setItems(r, i, 0);

    // look inside every room (11 characters wide) for symbols
    for (int r = 0; r < TOTAL_ROOMS; r++)
    {
        char* line = mapLines[roomLine[r]];
        int len = strlen(line);
        for (int c = roomStartCol[r]; c < roomStartCol[r] + 11 && c < len; c++)
        {
            char ch = line[c];

            if (ch == '~')
                catRoom = r;
            else if (ch == '!')
                passengerRoom = r;
            else if (ch == ';')
                panelRoom = r;
            else if (ch == '^')
                cabinetRoom = r;
            else if (ch >= '0' && ch <= '9')
            {
                if (cluesSeen < 3)
                {
                    clueRoom[cluesSeen] = r;
                    clueDigit[cluesSeen] = ch - '0';
                    cluesSeen++;
                }
            }
            else
            {
                for (int i = 0; i < ITEM_COUNT - 1; i++)   // train key is not on the map
                {
                    if (ch == itemSymbol[i])
                    {
                        if (i == PACK)
                            setItems(r, i, 2);   // the project says two energy packs
                        else
                            setItems(r, i, 1);
                    }
                }
            }
        }
    }

    if (catRoom == -1 || passengerRoom == -1 || panelRoom == -1 || cabinetRoom == -1 || cluesSeen < 3)
    {
        cout << "Warning: some objects were missing from the map, using default places." << endl;
        setDefaultEntities();
    }
    return true;
}

void loadInitialState(const char fileName[])
{
    // defaults in case the file is missing
    startEnergy = 100;
    startTime = 100;
    maxEnergy = 100;
    maxTime = 100;

    ifstream file(fileName);
    if (!file)
    {
        cout << "Warning: " << fileName << " not found, using default values." << endl;
        return;
    }

    char word[50];
    while (file >> word)
    {
        if (strcmp(word, "INITIAL_ENERGY:") == 0)
            file >> startEnergy;
        else if (strcmp(word, "INITIAL_TIME:") == 0)
            file >> startTime;
        else if (strcmp(word, "MAX_ENERGY:") == 0)
            file >> maxEnergy;
        else if (strcmp(word, "MAX_TIME:") == 0)
            file >> maxTime;

        if (file.fail())   // number was missing or wrong
        {
            cout << "Warning: " << fileName << " has bad data, using default values." << endl;
            startEnergy = 100;
            startTime = 100;
            maxEnergy = 100;
            maxTime = 100;
            break;
        }
    }
    file.close();

    // the project says values stay between 0 and 100
    if (maxEnergy <= 0 || maxEnergy > 100)
        maxEnergy = 100;
    if (maxTime <= 0 || maxTime > 100)
        maxTime = 100;
    if (startEnergy <= 0 || startEnergy > maxEnergy)
        startEnergy = maxEnergy;
    if (startTime <= 0 || startTime > maxTime)
        startTime = maxTime;
}

void newGame(int startRoom)
{
    currentRoom = startRoom;
    energy = startEnergy;
    timeLeft = startTime;
    score = 0;
    emergencyTrips = 3;

    for (int i = 0; i < 3; i++)
        clueFound[i] = false;
    fuseInstalled = false;
    cabinetOpen = false;
    passengerRescued = false;
    catSecured = false;
    trainBoarded = false;
    keyScored = false;
    passScored = false;

    for (int i = 0; i < ITEM_COUNT; i++)
        inventory[i] = 0;

    histCount = 0;
    totalActions = 0;
    addHistory(ACT_START);
    totalActions = 0;   // start is not a real action
}
// looks for building.txt in a few places, because the program can be
// run from the project folder, from a build folder, or next to the files
bool findDataFolder()
{
    char places[4][MAX_PATH] = {"data/", "../data/", "../../data/", ""};
    // the out folder sits next to the data folder
    char outPlaces[4][MAX_PATH] = {"out/", "../out/", "../../out/", ""};
    char path[MAX_PATH];

    for (int i = 0; i < 4; i++)
    {
        strcpy(path, places[i]);
        strcat(path, BUILDING_FILE);
        ifstream test(path);
        if (test)
        {
            strcpy(dataFolder, places[i]);
            strcpy(outFolder, outPlaces[i]);
            return true;
        }
    }
    strcpy(dataFolder, "data/");   // not found, use the default folders
    strcpy(outFolder, "out/");
    return false;
}
