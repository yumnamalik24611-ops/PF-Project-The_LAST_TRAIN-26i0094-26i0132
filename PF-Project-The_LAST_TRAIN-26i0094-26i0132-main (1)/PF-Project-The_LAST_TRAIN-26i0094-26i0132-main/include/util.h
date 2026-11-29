#ifndef UTIL_H
#define UTIL_H

#include "state.h"

// Small helper functions used everywhere

int roomIndex(int floorNo, int roomNo);
int floorOf(int r);
int roomOf(int r);
void printRoomCode(int r);
void clampValue(int& value, int maxValue);
int readNumber(int low, int high);
int findWord(char line[], const char word[]);
void makePath(char path[], const char fileName[]);
void makeOutPath(char path[], const char fileName[]);

#endif
