
#ifndef PLAYER_H
#define PLAYER_H
#include "v2d.h"
#include "game.h"

#include "colidables.h"
#include <math.h>


#define turning_speed 3.14/30
#define acceleration_speed 2
class checkpoint;
class map;

class player
{
//protected:
public:
	v2d position;
	v2d v;
	float a;
	const int sizex=30;
	const int sizey=60;
	float rotation; //in radians
	int score;
	int time;
	int is_turning; //0 - no, -1 - left, 1 - right
	int is_accelerating; //0 - no , -1 backwards, 1 forwards
	ALLEGRO_BITMAP* model;
	const barrier *check_collision(map * game_info,float stored_momentum) const;
public:
	~player(){}
	void reset()
	{
		position.x=200;
		position.y=200;
		v.x=0;
		v.y=0;
		rotation=0;
	}
	void draw();
	void draw_at(v2d offset);
	void draw_offset(v2d offset);
	void move(map * game_info);
	player(ALLEGRO_BITMAP* image)
	{
		score=0;position.x=200;position.y=200;v.x=0;v.y=0;a=0,rotation=0;model=image;time=0;
	}
	player(float _rotation,float x,float y,ALLEGRO_BITMAP* image)
	{
		score=0;position.x=x;position.y=y;v.x=0;v.y=0;a=0,rotation=_rotation;model=image;time=0;
	}
	void update_frame(map * game_info);	
		
	float move_till_collision(const barrier* c_object, v2d collision_point,float stored_momentum, checkpoint * tch);
	
	void add_speed(v2d _v) {v.x+=_v.x; v.y+=_v.y;}
	
	void rotate(float _r) {rotation+=_r;}
	v2d get_position() {return position;}
	v2d get_v() {return v;}
	float get_a() {return a;}
	float get_sizex() {return sizex;}
	float get_sizey() {return sizey;}
	float get_rotation() {return rotation;}
};

#endif
