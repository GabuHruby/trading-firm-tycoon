/* 
 * Gabriel Porto Hruby
 * visuals.h
*/
#ifndef VISUALS_H
#define VISUALS_H

#include "game.h"

#define WIN_H 700
#define WIN_W 1000

typedef enum { HIT_NONE, HIT_TITLE_NEW, HIT_TITLE_CONTINUE, HIT_TITLE_QUIT, HIT_TAB, HIT_SAVE, HIT_TRADE, HIT_BUY_AMT, HIT_PROD }  HitType;

typedef struct { HitType type; int index; } Hit;

//struct for rect to be easier to work with since the visuals will use a LOT of rectangles
typedef struct { int x, y, w, h; } Rect;

//All colors
typedef enum{
	C_BG, C_PANEL, C_PANEL_HI, C_BORDER, C_TEXT, C_GREEN, C_GREEN_DK, C_RED, C_RED_DK, C_GOLD, C_GOLD_DK, C_BLUE, C_BLUE_DK, C_GREY_LT, C_GREY, C_WHITE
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

//shared
void draw_topbar(Visuals *v, Game *g);
void draw_newsbar(Visuals *v, Game *g);

//desk
void draw_cash(Visuals *v, Game *g);
void draw_trade_button(Visuals *v, Game *g);
void draw_producers(Visuals *v, Game *g);

//general objects (many of the blocks build on each other)
int rect_contains(Rect a, int x, int y);
Rect rect_make(int x, int y, int w, int h);
void format_money(double val, char *buffer);
int visual_producer_visible(Game *g, int i);

Rect rect_title(int idx);
Rect rect_topbar();
Rect rect_newsbar();
Rect rect_tab(int i);
Rect rect_save();

Rect rect_cash();
Rect rect_trade();
Rect rect_hire_header();
Rect rect_buy_amt(int i);
Rect rect_producer(int i);

void draw_outline(Rect a, CID c);
void draw_fill(Rect a, CID c);
void draw_panel(Rect a, CID bg, CID border);
void draw_button(Visuals *v, Rect a, CID background, CID border, CID fc, FID f, char *s);

//text
void draw_str(Visuals *v, int x, int y, char *s);
void draw_text(Visuals *v, FID f, CID c, int x, int y, char *s);
void draw_text_center(Visuals *v, FID f, CID c, int cx, int cy, char *s);
void draw_text_right(Visuals *v, FID f, CID c, int right, int y, char *s);

//main screen 
void draw_title(Visuals *v, Game *g);
void draw_desk(Visuals *v, Game *g);
void draw_research(Visuals *v, Game *g);
void draw_ipo(Visuals *v, Game *g);

//ALL public calls from other files
void visuals_init(Visuals *v);
void show_visuals(Visuals *v, Game *g);

#endif
