/* 
 * Gabriel Porto Hruby
 * visuals.c
*/

#include <stdio.h>
#include <string.h>
#include "gfx2.h"
#include "visuals.h"

//funcs used whithin file only (jacob said not to use static funcs)

void set_color(CID c){
	switch(c){
		case C_BG: gfx_color(10, 20, 30); break;
		case C_PANEL: gfx_color(20, 30, 35); break;
		case C_PANEL_HI: gfx_color(35, 40, 50); break;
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
		case C_GREY: gfx_color(70, 80, 90); break;
		case C_GREY_LT: gfx_color(140, 150, 160); break;
		case C_WHITE: gfx_color(255, 255, 255); break;
	}
}

void use_font(Visuals *v, FID f){
	//default
	char *name = "6x13";
	int w = 6, h = 13;

	if(v->font == f) return;

	switch(f){
		case F_SMALL: name = "6x13"; w = 6; h = 13; break;
		case F_BODY: name = "9x15"; w = 9; h = 15; break;
		case F_BOLD: name = "9x15bold"; w = 9; h = 15; break;
		case F_MED: name = "10x20"; w = 10; h = 20; break;
		case F_BIG: name = "10x20";    w = 10; h = 20; break;
	}
	
	gfx_changefont(name);
	v->font = f; v->fw = w; v->fh = h;
}

//TITLE SCREEN
void draw_title(Visuals *v, Game *g){
	int cx = WIN_W/2;
	
	//Add a trendline up for visuals if time permits
	
	int start_x = cx-150; //start x for object
	int objects_w = WIN_W / 3.1;

	draw_text_center(v, F_BIG, C_WHITE, cx, 120, "TRADING FIRM TYCOON");
	set_color(C_GREEN);
	gfx_fill_rectangle(start_x, 140, objects_w, 3);
	draw_text_center(v, F_BODY, C_GREY_LT, cx, 160, "from one intern to a hedge fund");	

	draw_button(v, rect_title(0), C_GREEN_DK, C_GREEN, C_GREEN, F_BIG, "NEW FIRM");
	if(g->save_exists){
		draw_button(v, rect_title(1), C_BLUE_DK, C_BLUE, C_BLUE, F_BIG, "CONTINUE");
	}else{
		draw_button(v, rect_title(1), C_PANEL, C_GREY, C_GREY, F_BIG, "NO SAVE FOUND");
	}
	draw_button(v, rect_title(2), C_PANEL, C_BORDER, C_GREY_LT, F_BIG, "QUIT");
	draw_text_center(v, F_SMALL, C_GREY_LT, cx, WIN_H - 24, "Gabriel Hruby - CSE 20311 Fundamentals of Computing - Lab 11");
}

//DESK SCREEN
void draw_desk(Visuals *v, Game *g){
	draw_topbar(v, g);
	draw_cash(v, g);
	draw_trade_button(v, g);
	draw_producers(v, g);
	draw_newsbar(v, g);
}

void draw_cash(Visuals *v, Game *g){
	Rect a = rect_cash();
	char money[32], rate[32], click[32], buffer[96];

	draw_panel(a, C_PANEL, C_BORDER);

	format_money(g->cash, money);
	sprintf(buffer, "$%s", money);
	draw_text(v, F_BIG, C_WHITE, a.x + 16, a.y + 34, buffer);

	format_money(g->income, rate);
	format_money(game_click_value(g), click);
	sprintf(buffer, "+$%s /s", rate);
	draw_text(v, F_BODY, C_GREEN, a.x+16, a.y + 60, buffer);
	sprintf(buffer, "$%s per click", click);
	draw_text_right(v, F_BODY, C_GREY, a.x + a.w - 16, a.y + 34, buffer);

	//active events will go here when I have time to make them.
}

void draw_trade_button(Visuals *v, Game *g){
	Rect a = rect_trade();
	int pressed = (g->time - g->last_click) < 0.12;
	int offset = pressed ? 3 : 0;
	Rect face = rect_make(a.x + offset, a.y + offset, a.w - 3, a.h - 3);
	XPoint arrow[3];
	char buffer[48];
	int cx = face.x+face.w/2;
	int cy = face.y+face.h/2;

	//draw_fill
	if(!pressed){
		draw_fill(rect_make(a.x + 3, a.y + 3, a.w-3, a.h-3), C_GREEN_DK);
	}
	draw_panel(face, pressed ? C_GREEN_DK : C_PANEL_HI, C_GREEN);

	// up arrow
	arrow[0].x = cx; arrow[0].y = cy - 60;
	arrow[1].x = cx - 25; arrow[1].y = cy - 28;
	arrow[2].x = cx + 25; arrow[2].y = cy - 28;
	set_color(C_GREEN);
	gfx_fill_polygon(arrow, 3);
	gfx_fill_rectangle(cx - 9, cy - 30, 20, 20);

	draw_text_center(v, F_BIG, C_GREEN, cx, cy+10, "EXECUTE TRADE");
	sprintf(buffer, "%d trades executed", g->tot_clicks);
	draw_text_center(v, F_SMALL, C_GREY_LT, cx, cy + 50, buffer);
}

void draw_producers(Visuals *v, Game *g){
	int amounts[3] = {1, 10, 100};
	Rect h = rect_hire_header();
	char buffer[64], money[32];

	//header
	draw_text(v, F_BOLD, C_TEXT, h.x + 2, h.y + 21, "HIRE AND BUILD");
	for(int i = 0; i < 3; i++){
		int on = (g->buy_amount == amounts[i]);
		sprintf(buffer, "x%d", amounts[i]);
		if(on){
			draw_button(v, rect_buy_amt(i), C_BLUE_DK, C_BLUE, C_BLUE, F_BOLD, buffer);
		}else{
			draw_button(v, rect_buy_amt(i), C_PANEL, C_BORDER, C_GREY, F_BOLD, buffer);
		}
	}

	//producers
	for(int i = 0; i < NUM_PROD; i++){
		Producer *p = &g->producers[i];
		Rect a = rect_producer(i);
		double cost, rate;
		int allowed;
		Rect icon = rect_make(a.x + 10, a.y + 10, 44, 44);
		char letter[2];

		if(!visual_producer_visible(g, i)){
			draw_panel(a, C_BG, C_PANEL_HI);
			draw_text_center(v, F_BODY, C_GREY, a.x + a.w/2, a.y + a.h/2, "??? keep hiring to unlock");
			continue;
		}
		
		cost = game_bulk_cost(g, i, g->buy_amount);
		allowed = g->cash >= cost;
		rate = p->count * p->base_rate * p->mult;

		if(allowed){
			draw_panel(a, C_PANEL_HI, C_GREEN_DK);
		}else{	
			draw_panel(a, C_PANEL, C_BORDER);
		}
		
		//letter icon
		letter[0] = p->name[0]; letter[1] = '\0';
		draw_button(v, icon, allowed ? C_GREEN_DK : C_BLUE_DK, allowed ? C_GREEN : C_BLUE, allowed ? C_GREEN : C_BLUE, F_BIG, letter);
		draw_text(v, F_BOLD, C_TEXT, a.x + 65, a.y + 25, p->name);
		format_money(rate, money);
		sprintf(buffer, "owned %d   +$%s /s", p->count, money);
	   	draw_text(v, F_SMALL, C_GREY, a.x + 65, a.y + 50, buffer);
		
		format_money(cost, money);
		sprintf(buffer, "$%s", money);
		draw_text_right(v, F_BIG, allowed ? C_GREEN : C_RED, a.x + a.w - 14, a.y + 30, buffer);
		if(g->buy_amount > 1){
			sprintf(buffer, "for x%d", g->buy_amount);
			draw_text_right(v, F_SMALL, C_GREY, a.x+a.w-15, a.y+50, buffer);
		}
	}	
}


//RESEARCH SCREEN
void draw_research(Visuals *v, Game *g){
	return;
}

//IPO SCREEN
void draw_ipo(Visuals *v, Game *g){
	return;
}

//Shared object (Topbar and Newbar)
void draw_topbar(Visuals *v, Game *g){
	char *names[3] = { "1 Desk", "2 Research", "3 IPO" };
	int active;
	
	draw_fill(rect_topbar(), C_PANEL);
	set_color(C_BORDER);
	gfx_line(0, WIN_H/17, WIN_W, WIN_H/17);

	for(int i = 0; i < 3; i++){
		active = 0;
		if(g->screen == SCREEN_DESK + i){
			draw_button(v, rect_tab(i), C_BLUE_DK, C_BLUE, C_BLUE, F_BOLD, names[i]);
		}else{
			draw_button(v, rect_tab(i), C_PANEL, C_BORDER, C_GREY, F_BOLD, names[i]);
		}
	}

	char right_text[64];
	sprintf(right_text, "Reputation %d (+d%%)", g->rep, g->rep * 2);
	draw_text_right(v, F_BODY, C_GOLD, rect_save().x - WIN_W/62.5, WIN_H/26.8, right_text);
	draw_button(v, rect_save(), C_PANEL, C_BORDER, C_GREY, F_BODY, "S Save");
}

void draw_newsbar(Visuals *v, Game *g){
	Rect a = rect_newsbar();
	draw_fill(a, C_PANEL);
	set_color(C_BORDER);
	gfx_line(0, a.y, WIN_W, a.y);

	if(g->time < g->news_wait && g->news[0] != '\0'){
		draw_text(v, F_BOLD, C_GOLD, 16, (a.y+a.h/2) + v->fh / 2, "NEWS");
		draw_text(v, F_BODY, C_TEXT, 66, (a.y+a.h/2) + v->fh / 2, g->news);
	}else{
		draw_text(v, F_BODY, C_GREY_LT, 16, (a.y+a.h/2) + v->fh / 2, "1/2/3 switch screens      S save   Q quit");
	}
}


//GENERAL OBJECT CREATORS
int rect_contains(Rect a, int x, int y){
	return (a.x < x && a.y < y && a.x+a.w > x && a.y+a.h > y);
}

Rect rect_make(int x, int y, int w, int h){
	Rect a;
	a.x = x; a.y = y; a.w = w; a.h = h;
	return a;
}

void format_money(double val, char *buffer){
	char *suffix[] = { "", " K", " M", " B", " T", " Qa", " Qi", " Sx" };
	int k = 0; // number of suffixs in the suffix array
	
	if(val < 100.0){
		sprintf(buffer, "%.0f", val);
		return;
	}

	while (val >= 1000.0 && k < 7){
		val /= 1000.0;
		k++;
	}
	sprintf(buffer, "%.2f%s", val, suffix[k]);
}

int visual_producer_visible(Game *g, int i){
	if( i < 2 ) return 1;
	return g->producers[i].count > 0 || g->producers[i-1].count > 0;
}
	

//ALL RECTS (need these so that I can use the same ones for collision detection!)

Rect rect_title(int idx){
	int start_x = WIN_W/2 -150; //start x for object
	int objects_w = WIN_W / 3.1;
	int button_h = WIN_H / 13;
	int start_y = WIN_H / 2.1;
	return rect_make(start_x, start_y + idx * 80, objects_w, button_h);
}

Rect rect_topbar(){ return rect_make(0, 0, WIN_W, WIN_H / 17 - 1); }
Rect rect_newsbar(){ return rect_make(0, WIN_H - 36, WIN_W, 36); }
Rect rect_tab(int i) { return rect_make(12 + i * (WIN_W/7.813), 8, WIN_W/8.33, WIN_H/25); }
Rect rect_save(){ return rect_make(WIN_W - WIN_W/10, 8, WIN_H/10.4, WIN_H/25); }

Rect rect_cash(){ return rect_make(12, 56, WIN_W/2.5, WIN_H/7.5); }
Rect rect_trade(){ return rect_make(12, 166, WIN_W/2.5, WIN_H/1.455); }
Rect rect_hire_header(){ return rect_make(424, 56, 565, 30); }
Rect rect_buy_amt(int i){ return rect_make(WIN_W-8-(3-i)*64, 55, 60, 30); }
Rect rect_producer(int i){ return rect_make(424, 94 + i*70, 565, 64); }

void draw_button(Visuals *v, Rect a, CID bg, CID border, CID fc, FID f, char *s){
	draw_panel(a, bg, border);
	draw_text_center(v, f, fc, a.x + a.w / 2, a.y + a.h/2, s);
}

void draw_panel(Rect a, CID bg, CID border){
	draw_fill(a, bg);
	draw_outline(a, border);
}

void draw_fill(Rect a, CID c){
	set_color(c);
	gfx_fill_rectangle(a.x, a.y, a.w, a.h);
}

void draw_outline(Rect a, CID c){
	set_color(c);
	gfx_rectangle(a.x, a.y, a.w-1, a.h-1);
}


//the draw str func is used to draw text larger than the max available in gfx
void draw_str(Visuals *v, int x, int y, char *s){
	gfx_text(x, y, s);
	//BIG will draw twice next to each other to make it seem bold.
	if(v->font = F_BIG){
		gfx_text((x+1), y, s);
	}
}

void draw_text(Visuals *v, FID f, CID c, int x, int y, char *s){
	use_font(v, f);
	set_color(c);
	draw_str(v, x, y, s);
}

void draw_text_center(Visuals *v, FID f, CID c, int cx, int cy, char *s){
	use_font(v, f);
	set_color(c);

	int left_x = cx - (strlen(s) * v->fw) / 2;
	int base_y = cy + (v->fh) / 2;
	draw_str(v, left_x, base_y, s);
}

void draw_text_right(Visuals *v, FID f, CID c, int right, int y, char *s){
	use_font(v, f);
	set_color(c);
	int left_x = right - strlen(s) * v->fw;
	draw_str(v, left_x, y, s);
}

//PUBLIC funcs
void visuals_init(Visuals *v){
	v->last_screen = SCREEN_NONE;
	v->font = FONT_NONE; //both are enums, change so that they are also enums?
	v->fw = 6;
	v->fh = 13;
	gfx_clear_color(0, 10, 30);
}

void show_visuals(Visuals *v, Game *g){ //pointer or struct

	//clear when switching screen only to limit flickering
	if(g->screen != v->last_screen){
		gfx_clear_color(13, 17, 23);
		gfx_clear();
		v->last_screen=g->screen;
		if(g->screen == SCREEN_TITLE){
			draw_title(v, g);
		}
	}
	
	if (g->screen == SCREEN_TITLE) {
		gfx_flush();
   		return;
	}

	switch(g->screen){
		case SCREEN_TITLE: draw_title(v, g);  break;
		case SCREEN_DESK: draw_desk(v, g); break;
		case SCREEN_RESEARCH: draw_research(v, g); break;
		case SCREEN_IPO: draw_ipo(v, g); break;
	}
	
	gfx_flush();
}

