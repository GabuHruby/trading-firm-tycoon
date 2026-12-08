/*
 * Gabriel Porto Hruby
 * input_handler.c
*/

#include "input_handler.h"
#include "visuals.h"

void find_hit_panel(Game *g, int x, int y){
	//use the location to find what it hit depending on what screen you are.
	return;	
}

void handle_click(Game *g, int x, int y, int *running){
	Hit h = find_hit_panel(g, x, y);

	switch(h.type){
		case HIT_TITLE_NEW:
			game_init(g);
			g->scree = SCREEN_DESK;
			break;
	//keep it going
}

void handle_key(Game *g, char c, int *running){
	return;
}


