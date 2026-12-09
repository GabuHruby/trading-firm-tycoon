/* 
 * Gabriel Porto Hruby
 * save.c
*/

#include <stdio.h>
#include "save.h"
#include "game.h"

int save_exists(char *s){
	FILE *fp = fopen(s, "r");
	if (fp != NULL){
		fclose(fp);
   		return 1;
	}
	return 0;
}

int save_write(Game *g, char *s){
	FILE *fp = fopen(s, "w");
	if (fp == NULL){
		return 0;
	}

	fprintf(fp, "%.4f %.4f %d %d\n", g->cash, g->run_earned, g->rep, g->tot_clicks);
	for(int i = 0; i < NUM_PROD; i++){
		fprintf(fp, "%d ", g->producers[i].count);
	}
	fprintf(fp, "\n");
	for(int i = 0; i < NUM_UPG; i++){
		fprintf(fp, "%d ", g->upgrades[i].bought);
	}
	fprintf(fp, "\n");
	fclose(fp);
	return 1;
}
   		
int save_load(Game *g, char *s){
	FILE *fp = fopen(s, "r");
	
	fscanf(fp, "%lf %lf %d %d", &g->cash, &g->run_earned, &g->rep, &g->tot_clicks);
	for(int i = 0; i < NUM_PROD; i++){
		fscanf(fp, "%d ", &g->producers[i].count);
	}
	for(int i = 0; i < NUM_UPG; i++){
		fscanf(fp, "%d ", &g->upgrades[i].bought);
	}

	fclose(fp);
	// have a function to apply the upgrades when I make them work
	game_recompute_income(g);
	game_set_news(g, "Welcome back. Firm loaded.", 3.0);
	return 1;
}	

