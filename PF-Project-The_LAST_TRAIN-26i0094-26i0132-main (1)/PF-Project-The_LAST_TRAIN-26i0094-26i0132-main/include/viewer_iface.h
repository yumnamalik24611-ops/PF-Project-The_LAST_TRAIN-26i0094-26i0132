#ifndef VIEWER_IFACE_H
#define VIEWER_IFACE_H

#include "state.h"

// Everything that prints the game on the screen

void showStatus();
void showGameMenu();
void showHelp();
void drawRoom(char line[], int r);
void showMap();
void showObjectives();

#endif
