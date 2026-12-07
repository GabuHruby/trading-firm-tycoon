/* 
 * Gabriel Porto Hruby
 * visuals.h
*/

#define WIN_H 700
#define WIN_W 1000

typedef struct{
	int last_screen;
	int font;
	int fw, fh;
} Visuals;

void visuals_init(Visuals *v);
void show_visuals(Visuals *v, Game *g);


