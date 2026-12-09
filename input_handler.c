/*
 * Gabriel Porto Hruby
 * input_handler.c
*/

#include <stdio.h>
#include "input_handler.h"
#include "visuals.h"
#include "game.h"
#include "save.h"

Hit find_hit_panel(Game *g, int x, int y){
	//use the location to find what it hit depending on what screen you are.
	Hit hit;
	hit.type = HIT_NONE;
	hit.index = 0;
	
	if(g->screen != SCREEN_TITLE){
		for(int i = 0; i < 3; i++) {
			if(rect_contains(rect_tab(i), x, y)){
				hit.type = HIT_TAB;
				hit.index = SCREEN_DESK + i;
				return hit;
			}
		}
		if (rect_contains(rect_save(), x, y)){
			hit.type = HIT_SAVE;
			return hit;
		}
	}

	switch(g->screen){
		case SCREEN_TITLE:
			if(rect_contains(rect_title(0), x, y)){
				hit.type = HIT_TITLE_NEW;
				return hit;
			}else if(rect_contains(rect_title(1), x, y) && g->save_exists){
				hit.type = HIT_TITLE_CONTINUE;
				return hit;
			}else if(rect_contains(rect_title(2), x, y)){
				hit.type = HIT_TITLE_QUIT;
				return hit;
			}
			break;
		case SCREEN_DESK:
			if(rect_contains(rect_trade(), x, y)){
				hit.type = HIT_TRADE;
				return hit;
			}
			for(int i = 0; i < 3; i++){
				if(rect_contains(rect_buy_amt(i), x, y)){
					hit.type = HIT_BUY_AMT;
					hit.index = i == 0 ? 1 : i == 1 ? 10 : 100;
					return hit;
				}
			}
			for(int i = 0; i < NUM_PROD; i++){
				if(visual_producer_visible(g, i) && rect_contains(rect_producer(i), x, y)){
					hit.type = HIT_PROD;
					hit.index = i;
					return hit;
				}
			}
			break;


	}
	return hit;	
}

void handle_click(Game *g, int x, int y, int *running, char *SAVE_FILE){
	Hit h = find_hit_panel(g, x, y);
	
	switch(h.type){
		case HIT_TITLE_NEW:
			game_init(g);
			g->screen = SCREEN_DESK;
			break;
		case HIT_TITLE_CONTINUE:
			game_init(g);
			save_load(g, SAVE_FILE);
			g->screen = SCREEN_DESK;
			break;
		case HIT_TITLE_QUIT:
			*running = 0;
			break;
		case HIT_TAB:
			g->screen = h.index;
			break;
		case HIT_SAVE:
			if(save_write(g, SAVE_FILE)){
				game_set_news(g, "Firm saved.", 3.0);
			}
			break;
		case HIT_TRADE:
			game_click_trade(g);
			break;
		case HIT_BUY_AMT:
			g->buy_amount = h.index;
			break;
		case HIT_PROD:
			game_buy_producer(g, h.index);
			break;
	}
}

void handle_key(Game *g, char c, int *running, char *SAVE_FILE){
	if(g->screen == SCREEN_TITLE){
		if(c=='q'){
			*running = 0;
		}
		return;
	}

	switch(c){
		case '1': g->screen = SCREEN_DESK; break;
		case '2': game_set_news(g, "RESEAERCH PAGE STILL UNDER CONSTRUCTION!", 3.0); break;
		case '3': game_set_news(g, "IPO PAGE STILL UNDER CONSTRUCTION!", 3.0); break;
		case 's':
			if(save_write(g, SAVE_FILE)){
				game_set_news(g, "Firm saved.", 3.0);
				break;
			}
		case 'd':
			g->cash += 1e6;
			g->run_earned += 1e6;
			game_set_news(g, "WHERE DID THAT COME FROM: +$1 M", 3.0);
			break;
		case 'q':
			save_write(g, SAVE_FILE);
			*running = 0;
			break;
		}
}


