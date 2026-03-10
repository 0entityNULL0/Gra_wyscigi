
#ifndef GAME_H
#define GAME_H

#include <vector>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include "v2d.h"
#include "player.h"
#include "map.h"
#include "menus.h"
class map;
class game
{
	const int screenx=1200;
	const int screeny=700;
	int current_menu;
	std::vector <menu*> menus;
	std::vector <ALLEGRO_BITMAP*> player_models;
	ALLEGRO_FONT* font;
	ALLEGRO_EVENT_QUEUE* queue;
	ALLEGRO_TIMER* timer;
	ALLEGRO_DISPLAY* display ;
	map * mapa;
	bool board_being_played;
	bool game_paused;
	void draw();
	void draw_board();
	
	
	int load_assets();
	int start_allegro();
	void unload_all();
public:
	int run_game();
	game(){}
	~game(){unload_all();printf("o\n");}
};

#endif
