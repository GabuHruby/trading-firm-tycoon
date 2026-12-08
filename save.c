/* 
 * Gabriel Porto Hruby
 * x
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
	/*FILE *fp = fopen(s, "w");
	if (fp != NULL){
		return;
	}*/
	return 1;
}
   		
int save_load(Game *g, char *s){
	return 1;
}	

