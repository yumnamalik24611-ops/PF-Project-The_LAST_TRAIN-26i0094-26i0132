#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "state.h"

// The game loop and the actions picked from the menu

void inspectRoom();
void pickUpMenu();
void useItemMenu();
bool mainMenu();
int runGame();
void showEnding(int result);

#endif
