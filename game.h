/*
 * Gabriel Porto Hruby
 * game.h
*/
#ifndef GAME_H
#define GAME_H

#define NUM_PROD 8
#define NUM_UPG 8
#define MAX_PREREQS 3
#define MAX_EVENTS 8

typedef enum {
	SCREEN_NONE = -1, SCREEN_TITLE, SCREEN_DESK, SCREEN_RESEARCH, SCREEN_IPO
} GameScreen;

typedef enum {
	EFF_CLICK, EFF_PROD, EFF_GLOBAL
} EffectType;

typedef enum {
	EV_CLICK, EV_INCOME, EV_CRASH
} EventType;

typedef struct{
	char name[32];
	int count;
	double base_cost;
	double base_rate;
	double mult;
} Producer;

typedef struct{
	char name[32];
	char desc[64];
	double cost;
	int prereqs[MAX_PREREQS];
	int num_prereqs;
	EffectType effect; //who gets effect
	int target; //which prod gets effect
	int col, row;
	double mult;
	int bought;
} Upgrade;

typedef struct{
	EventType type;
	double expires_at;
	double mult;
} ActiveEvent;

typedef struct{
	ActiveEvent events[MAX_EVENTS];
	int size;
} EventsQueue;

typedef struct{
	double cash;
	double run_earned; //tot even with spending
	double click_base;
	double click_mult;
	double global_mult;
	double income;
	int rep;
	int buy_amount;
	int has_ipo;
	int selected_upgrade;
	int save_exists;
	int tot_clicks;
	double time;
	double last_click;
	Producer producers[NUM_PROD];
	Upgrade upgrades[NUM_UPG];
	EventsQueue events;
	GameScreen screen;
	char news[96];
	double news_wait;
} Game;

void set_producer(Producer *p, char *name, double cost, double rate);
void producers_init(Game *g);

void game_init(Game *g);
void game_update(Game *g, double dt);

void game_click_trade(Game *g);
void game_buy_producer(Game *g, int i);
void game_recompute_income(Game *g);

double game_click_value(Game *g);
double game_bulk_cost(Game *g, int i, int k); //prod i, amount k
void game_set_news(Game *g, char *msg, int i);

#endif
