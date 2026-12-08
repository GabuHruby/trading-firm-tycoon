/*
 * Gabriel Porto Hruby
 * input_handler.c
*/

#include "input_handler.h"
#include "visuals.h"

Hit find_hit_panel(Game *g, int x, int y){
	//use the location to find what it hit depending on what screen you are.
	Hit hit;
	hit.type = HIT_NONE;
	hit.index = 0;

	switch(g->screen){
		case SCREEN_TITLE:
			if(rect_contains(rect_title(0), x, y)){
				hit.type = HIT_TITLE_NEW;
			}else if(rect_contains(rect_title(1), x, y)){
				hit.type = HIT_TITLE_CONTINUE;
			}else if(rect_contains(rect_title(2), x, y)){
				hit.type = HIT_TITLE_QUIT;
			}
			break;
	}
	return hit;	
}

void handle_click(Game *g, int x, int y, int *running){
	Hit h = find_hit_panel(g, x, y);

	switch(h.type){
		case HIT_TITLE_NEW:
			//game_init(g);
			g->screen = SCREEN_DESK;
			break;
		case HIT_TITLE_CONTINUE:
			break;
		case HIT_TITLE_QUIT:
			*running = 0;
			break;
	//keep it going
	}
}

void handle_key(Game *g, char c, int *running){
	return;
}


