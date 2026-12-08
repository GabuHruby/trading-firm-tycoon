/*
 * Gabriel Porto Hruby
 * upgrades.h
*/

#ifndef UPGRADES_H
#define UPGRADES_H

#include "game.h"

void set_upgrades(Upgrade *u, char *name, char *desc, double cost, EffectType effect, int target, double value, int col, int row);
void set_prereq(Upgrade *u, int parent);
void upgrades_init(Game *g);


#endif
