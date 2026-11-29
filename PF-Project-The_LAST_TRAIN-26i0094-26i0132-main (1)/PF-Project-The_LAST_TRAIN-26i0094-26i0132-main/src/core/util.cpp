// util.cpp
// Small helper functions used everywhere

#include <iostream>
#include <fstream>
#include <cstring>
#include "util.h"
using namespace std;

int roomIndex(int floorNo, int roomNo)
{
    return (floorNo - 1) * 4 + (roomNo - 1);
}

int floorOf(int r)
{
    return r / 4 + 1;
}

int roomOf(int r)
{
    return r % 4 + 1;
}

void printRoomCode(int r)
{
    cout << "F" << floorOf(r) << "-R" << roomOf(r);
}

// keeps value between 0 and maxValue (value is changed directly because of &)
void clampValue(int& value, int maxValue)
{
    if (value < 0)
        value = 0;
    if (value > maxValue)
        value = maxValue;
}

// reads a number from the user between low and high
// if the user types letters it asks again instead of crashing
int readNumber(int low, int high)
{
    int num;
    while (true)
    {
        cin >> num;
        if (cin.eof())   // input finished (ctrl+z / end of file), treat it as 0 = back/quit
            return 0;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "That is not a number, try again: ";
            continue;
        }
        cin.ignore(1000, '\n');
        if (num < low || num > high)
        {
            cout << "Enter a number from " << low << " to " << high << ": ";
            continue;
        }
        return num;
    }
}

// finds word inside line, returns the column where it starts or -1
int findWord(char line[], const char word[])
{
    int lineLen = strlen(line);
    int wordLen = strlen(word);
    for (int i = 0; i + wordLen <= lineLen; i++)
    {
        int j = 0;
        while (j < wordLen && line[i + j] == word[j])
            j++;
        if (j == wordLen)
            return i;
    }
    return -1;
}
// joins the data folder and a file name, e.g. "data/" + "savegame.txt"
void makePath(char path[], const char fileName[])
{
    strcpy(path, dataFolder);
    strcat(path, fileName);
}
// joins the out folder and a file name, e.g. "out/" + "game_summary.txt"
void makeOutPath(char path[], const char fileName[])
{
    strcpy(path, outFolder);
    strcat(path, fileName);
}
