/* 
 * Gabriel Porto Hruby
 * upgrades.c
*/

#include <stdio.h>
#include <string.h>
#include "upgrades.h"
#include "game.h"


void set_upgrades(Upgrade *u, char *name, char *desc, double cost, EffectType effect, int target, double mult, int col, int row){
	strcpy(u->name, name);
	strcpy(u->desc, desc);
	u->cost = cost;
	u->effect = effect;
	u->target = target;
	u->mult = mult;
	u->col = col;
	u->row = row;
	u->bought = 0;
	u->num_prereqs = 0;
}

void set_prereq(Upgrade *u, int parent){
	u->prereqs[u->num_prereqs] = parent;
	u->num_prereqs++;
}

//Im only going to do 8 upgrades but might expand to 16 in the future
void upgrades_init(Game *g){
	Upgrade *u = g->upgrades;

	//First Column, no Prereqs
	set_upgrades(&u[0], "Python Training", "Teach the interns how to code and make trades.", 500, EFF_PROD, 0, 2.0, 0, 0);
	set_upgrades(&u[1], "Bloomverg Terminal", "Real market data on every desk.", 2000, EFF_CLICK, 0, 2.0, 0, 1);
	set_upgrades(&u[2], "Options Pricing", "Teach junior traders how to implement options pricing.", 8000, EFF_PROD, 2, 2.0, 0, 2);
	set_upgrades(&u[3], "Risk Desk", "Stops losses when market turn.", 15000, EFF_GLOBAL, 0, 1.1, 0, 3);

	//Second Column, has prerequisites
	set_upgrades(&u[4], "C++ Rewrite", "Rewrite all the code in C++ for increased speed.", 25000, EFF_PROD, 3, 2.0, 1, 0);
	set_prereq(&u[4], 0);
	set_upgrades(&u[5], "Fiber Optic Cables", "Install quick fibre optiocs from the server to the exchange.", 95000, EFF_PROD, 4, 2.0, 1, 1);
	set_prereq(&u[5], 1);
	set_upgrades(&u[6], "Machine Learning", "Gradient-boost everything.", 300000, EFF_PROD, 2, 3.0, 1, 2);
	set_prereq(&u[6], 2);
	set_upgrades(&u[7], "The Observer", "Access to satellite photos of store parking lots.", 500000, EFF_GLOBAL, 0, 1.25, 1, 3);
	set_prereq(&u[7], 3);
}
	


