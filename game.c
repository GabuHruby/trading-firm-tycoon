/* 
 * Gabriel Porto Hruby
 * game.c
*/

#include <stdio.h>
#include <string.h>
#include "math.h"
#include "game.h"
#include "upgrades.h"


void game_init(Game *g){
	g->cash = 0.0;
	g->run_earned = 0.0;
	g->click_base = 1.0;
	g->click_mult = 1.0;
	g->global_mult = 1.0;
	g->income = 0.0;
	g->rep = 0;
	g->buy_amount = 1; // 1, 10, 100 only
	g->has_ipo = 0;
	g->selected_upgrade = -1;
	g->save_exists = 0;
	g->tot_clicks = 0;
	g->time = 0.0;
	g->last_click = 0.0;

	producers_init(g);
	upgrades_init(g);
	//events_init(&g->events);
	g->screen = SCREEN_TITLE;
	g->news[0] = '\0';
	g->news_wait = 0.0;
}

void producers_init(Game *g){
	set_producer(&g->producers[0], "Intern" , 15, 0.1);
	set_producer(&g->producers[1], "Junior Trader" , 100, 1.0);
	set_producer(&g->producers[2], "Quant Researcher" , 1100, 10.0);
	set_producer(&g->producers[3], "Trading Server" , 12000, 50.0);
	set_producer(&g->producers[4], "Server Farm" , 130000, 250.0);
	set_producer(&g->producers[5], "HFT Desk" , 1.4e6, 1500.0);
	set_producer(&g->producers[6], "AI Trader" , 2.0e7, 8000.0);
	set_producer(&g->producers[7], "All-knowing trader" , 3.3e8, 44000.0);
}

void set_producer(Producer *p, char *name, double cost, double rate){
	strcpy(p->name, name);
	p->count = 0;
	p->base_cost = cost;
	p->base_rate = rate;
	p->mult = 1.0;
}

void game_update(Game *g, double dt){
	return;
}

double game_click_value(Game *g){
	return (g->click_base * g->click_mult + 0.2*g->income);
}

double game_bulk_cost(Game *g, int i, int k){
	Producer *p = &g->producers[i];
	return p->base_cost * pow(1.15, p->count) * (pow(1.15, k) - 1) / 0.15;
}

