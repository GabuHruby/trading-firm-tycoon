# Gabriel Porto Hruby
# MakeFile
 
project: project.o input_handler.o game.o upgrades.o save.o visuals.o gfx2.o
	gcc project.o input_handler.o game.o upgrades.o save.o visuals.o gfx2.o -lX11 -lm -o project
 
project.o: project.c game.h visuals.h upgrades.h save.h gfx2.h
	gcc -c project.c
 
game.o: game.c game.h upgrades.h
	gcc -c game.c
 
upgrades.o: upgrades.c upgrades.h game.h
	gcc -c upgrades.c

input_handler.o: input_handler.c input_handler.h visuals.h save.h game.h
 
#events.o: events.c events.h game.h
#	gcc -c events.c
 
save.o: save.c save.h game.h
	gcc -c save.c
 
visuals.o: visuals.c visuals.h game.h upgrades.h gfx2.h
	gcc -c visuals.c
 
clean:
	rm -f project.o game.o upgrades.o save.o visuals.o project
 
