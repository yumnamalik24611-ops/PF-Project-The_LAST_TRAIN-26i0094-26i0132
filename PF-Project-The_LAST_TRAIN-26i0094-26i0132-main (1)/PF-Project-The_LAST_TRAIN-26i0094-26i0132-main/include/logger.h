#ifndef LOGGER_H
#define LOGGER_H

#include "state.h"

// History, save / load and the game summary file

void addHistory(int action);
bool saveGame(const char fileName[]);
bool loadGame(const char fileName[]);
void writeSummary(const char fileName[], int result);

#endif
