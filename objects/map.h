
#ifndef MAP_H
#define MAP_H
#include "v2d.h"
#include "colidables.h"
#include "player.h"
#include <vector>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <iostream>

#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>

class player;

class checkpoint
{
private:
	v2d a;
	v2d b;


public:
	~checkpoint(){}
	checkpoint(float x1,float y1, float x2, float y2)
	{
		a.x=x1;
		a.y=y1;
		b.x=x2;
		b.y=y2;
	}
	bool did_pass(v2d position, v2d mov);
	void draw_offset(v2d pos)
	{
		al_draw_filled_rectangle(pos.x+a.x, pos.y+a.y, pos.x+b.x, pos.y+b.y, al_map_rgb_f(0, 1, 0));
	}
	void draw()
	{
		draw_offset({0,0});
	}
};

class map
{
protected:
	v2d map_size;
	ALLEGRO_FONT* font;
public:
	player *player1;
	std::vector <colidables*> all_colidables;
	std::vector <checkpoint*> road;
	int laps;
	map(float x,float y,ALLEGRO_FONT* _font,ALLEGRO_BITMAP* image)
	{
		font=_font;
		all_colidables.push_back(new map_barriers(x,y));
	}
	~map();
	bool check_win();
	v2d get_map_size() {return map_size;}
	v2d terrain_speed_change(v2d pos, v2d v,float rotation) {return terrain_speed_change2(pos,v,rotation);}
	v2d terrain_speed_change1(v2d pos, v2d v,float rotation) {v.x*=0.99;v.y*=0.99; return v;}
	v2d terrain_speed_change2(v2d pos, v2d v,float rotation);
	void draw();
	void draw_offset(v2d offset);
	void draw_barriers();
	void draw_barriers_offset(v2d offset);
	void update_frame();
	
};

class map1 : public map{
public:
	//~map1() : ~map(){}
	map1(ALLEGRO_FONT* font, ALLEGRO_BITMAP* image);
};

class map2 : public map{
public:
	//~map2() : ~map(){}
	map2(ALLEGRO_FONT* font, ALLEGRO_BITMAP* image);
};

class map3 : public map{
public:
	//~map3() : ~map(){}
	map3(ALLEGRO_FONT* font, ALLEGRO_BITMAP* image);
};
#endif
