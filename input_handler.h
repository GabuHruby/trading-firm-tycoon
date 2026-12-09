/*
 * Gabriel Porto Hruby
 * input_handler.h
*/

#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include "game.h"
#include "visuals.h"

Hit find_hit_panel(Game *g, int x, int y);
void handle_click(Game *g, int x, int y, int *running, char *SAVE_FILE);
void handle_key(Game *g, char c, int *running, char *SAVE_FILE);

#endif
