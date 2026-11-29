#ifndef LEVEL_H
#define LEVEL_H

#include "state.h"

// Loading the building, the starting values and the memory

bool findDataFolder();
void allocateMemory();
void freeMemory();
void connect(int a, int b, int type);
void setupConnections();
int countItems(int r, int item);
void setItems(int r, int item, int amount);
void setDefaultEntities();
void setDefaultItems();
bool loadBuilding(const char fileName[]);
void loadInitialState(const char fileName[]);
void newGame(int startRoom);

#endif
