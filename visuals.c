/* 
 * Gabriel Porto Hruby
 * visuals.c
*/

#include <stdio.h>
#include "visuals.h"

//All colors
typedef enum{
	C_BG, C_PANEL, C_BORDER, C_TEXT, C_GREEN, C_GREEN_DK, C_RED, C_RED_DK, C_GOLD, C_GOLD_DK, C_BLUE, C_BLUE_DK, C_WHITE
} CID;

//Fonts
typedef enum(
	F_SMALL, F_BOLD, F_MED, F_BIG
} FID;

//PRIVATE funcs

//PUBLIC funcs
void visuals_init(Visuals *v){
	v->last_screen = -1;
	r->font = -1; //both are enums, change so that they are also enums?
	r->fw = 6;
	r->fh = 13;
	gfx_clear_color(0, 10, 30);
}

void show_visuals(Visuals *v, Game *g){ //pointer or struct

	//clear when switching screen only to limit flickering
	//
	//

	switch(g->screen){
		case SCREEN_TITLE: //make title break;
		case SCREEN_DESK: //make desk break;
		case SCREEN_RESEARCH: //make research break;
		case SCREEN_IPO: //make IPO break;
	}
	gfx_flush();
}

