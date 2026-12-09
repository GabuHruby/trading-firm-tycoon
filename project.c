/* 
 * Gabriel Porto Hruby
 * project.c
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "gfx2.h"
#include "game.h"
#include "visuals.h"
#include "input_handler.h"
//#include "upgrades.h"
//#include "events.h"
#include "save.h"

#define SAVE_FILE "save.txt"
#define FPS 330000 //3 FPS 
#define AUTO_SAVE 30.0

//found how to do using AI (talked to proffessor already and he said it was ok)
double get_time(){
    struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return ts.tv_sec + ts.tv_nsec / 1e9;
}

int main(){
	Game g;
	Visuals v;
	int running = 1;
	double last, next_save;

	srand(time(NULL));
	game_init(&g);
	g.screen = SCREEN_TITLE;
	g.save_exists = save_exists(SAVE_FILE);
	
	gfx_open(WIN_W, WIN_H, "TRADING FIRM TYCOON!");
	visuals_init(&v);

	last = get_time();
	next_save = AUTO_SAVE;

	while(running){
		double now = get_time();
		double dt = now-last;
		last = now;

		while(gfx_event_waiting()){
			char c = gfx_wait();
			if(c == 1){
				handle_click(&g, gfx_xpos(), gfx_ypos(), &running, SAVE_FILE);
			}
			else{
				handle_key(&g, c, &running, SAVE_FILE);
			}
		}

		//game loop (off on title screen)
		if(g.screen != SCREEN_TITLE){
			game_update(&g, dt);
			if(g.time >= next_save){
				save_write(&g, SAVE_FILE);
				next_save = g.time + AUTO_SAVE;
			}
		}

		show_visuals(&v, &g);
		usleep(FPS);
	}

	return 0;
}

