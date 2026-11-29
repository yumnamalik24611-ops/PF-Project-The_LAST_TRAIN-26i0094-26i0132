#ifndef PHYSICS_H
#define PHYSICS_H

#include "state.h"

// Moving around the building and changing energy / time / score

void changeResources(int dEnergy, int dTime);
void addScore(int points);
void moveMenu();
bool isLift1Stop(int r);
bool isLift2Stop(int r);
void liftMenu();

#endif
