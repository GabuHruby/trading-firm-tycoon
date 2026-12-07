/* 
 * Gabriel Porto Hruby
 * visuals.h
*/
#ifndef VISUALS_H
#define VISUALS_H

#include "game.h"

#define WIN_H 700
#define WIN_W 1000

//struct for rect to be easier to work with since the visuals will use a LOT of rectangles
typedef struct { int x, y, w, h; } Rect;

//All colors
typedef enum{
	C_BG, C_PANEL, C_BORDER, C_TEXT, C_GREEN, C_GREEN_DK, C_RED, C_RED_DK, C_GOLD, C_GOLD_DK, C_BLUE, C_BLUE_DK, C_WHITE
} CID;

//Fonts
typedef enum {
	FONT_NONE = -1, F_SMALL, F_BODY, F_BOLD, F_MED, F_BIG
} FID;

typedef struct{
	GameScreen last_screen;
	FID font;
	int fw, fh;
} Visuals;

//ALL internal calls

//setters
void set_color(CID c);
void set_font(Visuals *v, FID f);

//general objects
void draw_str(Visuals *v, int x, int y, char *s);
void draw_text(Visuals *v, FID f, CID c, int x, int y, char *s);
void draw_text_center(Visuals *v, FID f, CID c, int cx, int cy, char *s);

//main screen 
void draw_title(Visuals *v, Game *g);
void draw_desk(Visuals *v, Game *g);
void draw_research(Visuals *v, Game *g);
void draw_ipo(Visuals *v, Game *g);

//ALL public calls from other files
void visuals_init(Visuals *v);
void show_visuals(Visuals *v, Game *g);

#endif
