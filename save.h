/*
 * Gabriel Porto Hruby
 * save.h
*/

#ifndef SAVE_H
#define SAVE_H

#include "game.h"

int save_write(Game *g, char *s);
int save_load(Game *c, char *s);
int save_exists(char *s);

#endif
