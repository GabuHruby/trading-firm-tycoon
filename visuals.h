/* 
 * Gabriel Porto Hruby
 * visuals.h
*/

#include "game.h"

#define WIN_H 700
#define WIN_W 1000

//All colors
typedef enum{
	C_BG, C_PANEL, C_BORDER, C_TEXT, C_GREEN, C_GREEN_DK, C_RED, C_RED_DK, C_GOLD, C_GOLD_DK, C_BLUE, C_BLUE_DK, C_WHITE
} CID;

//Fonts
typedef enum(
	FONT_NONE = -1, F_SMALL, F_BOLD, F_MED, F_BIG
} FID;

typedef struct{
	GameScreen last_screen;
	int font;
	int fw, fh;
} Visuals;

//internal calls
void set_color(ColorId c);

//main screen 
void draw_title(Visuals *v, Game *g);
void draw_desk(Visuals *v, Game *g);
void draw_research(Visuals *v, Game *g);
void draw_ipo(Visuals *v, Game *g);

//public calls from other files
void visuals_init(Visuals *v);
void show_visuals(Visuals *v, Game *g);


