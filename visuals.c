/* 
 * Gabriel Porto Hruby
 * visuals.c
*/

#include <stdio.h>
#include "visuals.h"

//funcs used whithin file only (jacob said not to use static funcs)

void set_color(ColorId c){
	switch(c){
		case C_BG: gfx_color(10, 20, 30); break;
		case C_PANEL: gfx_color(20, 30, 35); break;
		case C_BORDER: gfx_color(50, 55, 60); break;
		case C_TEXT: gfx_color(230, 240, 240); break;
		case C_GREEN: gfx_color(60, 185, 80); break;
		case C_GREEN_DK: gfx_color(20, 60, 30); break;
		case C_RED: gfx_color(250, 80, 70); break;
		case C_RED_DK: gfx_color(70, 25, 25); break;
		case C_GOLD: gfx_color(230, 180, 65); break;
		case C_GOLD_DK: gfx_color(70, 50, 15); break;
		case C_BLUE: gfx_color(90, 165, 255); break;
		case C_BLUE_DK: gfx_color(20, 40, 75); break;
		case C_WHITE: gfx_color(255, 255, 255); break;
	}
}


//TITLE SCREEN
void draw_title(Visuals *v, Game *g){
	int cx = WIN_W/2;
	
	//Add a trendline up for visuals if time permits
}

//DESK SCREEN
void draw_desk(Visuals *v, Game *g){
	return;
}

//RESEARCH SCREEN
void draw_research(Visuals *v, Game *g){
	return;
}

//IPO SCREEN
void draw_ipo(Visuals *v, Game *g){
	return;
}




//PUBLIC funcs
void visuals_init(Visuals *v){
	v->last_screen = SCREEN_NONE;
	r->font = FONT_NONE; //both are enums, change so that they are also enums?
	r->fw = 6;
	r->fh = 13;
	gfx_clear_color(0, 10, 30);
}

void show_visuals(Visuals *v, Game *g){ //pointer or struct

	//clear when switching screen only to limit flickering
	if(g->screen != r->last_screen){
		gfx_clear_color(13, 17, 23);
		gfx_clear();
		r->last_screen=g->screen;
	}

	switch(g->screen){
		case SCREEN_TITLE: //make title break;
		case SCREEN_DESK: //make desk break;
		case SCREEN_RESEARCH: //make research break;
		case SCREEN_IPO: //make IPO break;
	}
	gfx_flush();
}

