#include "map.h"

bool checkpoint::did_pass(v2d position, v2d mov)
{
		if(mov.x!=0)
		{
			float tmp_a= mov.y/mov.x;
			float tmp_b= position.y-position.x*tmp_a;
			float tmp_y =a.x*tmp_a+tmp_b;
			if(between1(a.y,b.y,tmp_y)&&(mov.x*mov.x+mov.y*mov.y)>=((position.x-a.x)*(position.x-a.x)+(position.y-tmp_y)*(position.y-tmp_y)))
				return true;
			tmp_y =b.x*tmp_a+tmp_b;
			if(between1(a.y,b.y,tmp_y)&&(mov.x*mov.x+mov.y*mov.y)>=((position.x-b.x)*(position.x-b.x)+(position.y-tmp_y)*(position.y-tmp_y)))
				return true;
		}
		if(mov.y!=0)
		{
			float tmp_a= mov.x/mov.y;
			float tmp_b= position.x-position.y*tmp_a;
			float tmp_x =a.y*tmp_a+tmp_b;
			if(between1(a.x,b.x,tmp_x)&&(mov.x*mov.x+mov.y*mov.y)>=((position.x-tmp_x)*(position.x-tmp_x)+(position.y-a.y)*(position.y-a.y)))
				return true;
			tmp_x =b.y*tmp_a+tmp_b;
			if(between1(a.x,b.x,tmp_x)&&(mov.x*mov.x+mov.y*mov.y)>=((position.x-tmp_x)*(position.x-tmp_x)+(position.y-b.y)*(position.y-b.y)))
				return true;
			
		}
		return false;
		
	}

void map::draw()
{
	draw_offset({0,0});
}
void map::draw_offset(v2d offset)
{
	draw_barriers_offset(offset);
	player1->draw_offset(offset);
	road[(player1->score)%road.size()]->draw_offset(offset);
	al_draw_textf(font, al_map_rgb(255, 255, 255), 0, 20, 0, "okrazenie=%d/%d",(player1->score)/road.size(),laps);
	al_draw_textf(font, al_map_rgb(255, 255, 255), 0, 40, 0, "time=%f",player1->time/30.0);
}
void map::draw_barriers()
{
	draw_barriers_offset({0,0});
}
void map::draw_barriers_offset(v2d offset)
{
	for(int i = 0 ; i < all_colidables.size();i++)
	{
		colidables *tmp=all_colidables[i];
		for(int j = 0; j < tmp->get_barriers_size(); j++)
		{
			const barrier* checked = tmp->get_barrier(j);
			al_draw_line( checked->get_hitbox().p1.x +offset.x,checked->get_hitbox().p1.y+offset.y,
			checked->get_hitbox().p2.x+offset.x,checked->get_hitbox().p2.y+offset.y,al_map_rgb_f(1, 0, 0), 2);
								
		}
	}
}
map1::map1(ALLEGRO_FONT* font, ALLEGRO_BITMAP* image) : map(1600,800,font,image)
{
	player1 = new player(3.14/2,800,600,image);
	all_colidables.push_back(new square_barriers(300.0,380.0,1300.0,420.0));
	laps=3;
		
	road.push_back(new checkpoint(775.0,0.0,825.0,380.0));
	road.push_back(new checkpoint(775.0,420.0,825.0,800.0));
}
map2::map2(ALLEGRO_FONT* font, ALLEGRO_BITMAP* image) : map(1600,800,font,image)
{
	player1 = new player(3.14/2,800,600,image);
	all_colidables.push_back(new square_barriers(300.0,380.0,1300.0,420.0));
	all_colidables.push_back(new single_barrier(300.0,0,0,300.0));
	all_colidables.push_back(new single_barrier(0,500,300,800));
	all_colidables.push_back(new single_barrier(1300.0,0,1600.0,300.0));
	all_colidables.push_back(new single_barrier(1600,500,1300.0,800));
	laps=3;
		
	road.push_back(new checkpoint(775.0,0.0,825.0,380.0));
	road.push_back(new checkpoint(775.0,420.0,825.0,800.0));
}
map3::map3(ALLEGRO_FONT* font, ALLEGRO_BITMAP* image) : map(1600,3000,font,image)
{
	player1 = new player(-3.14/2,1200.0,2820,image);
	all_colidables.push_back(new square_barriers(1200.0,580.0,1220.0,2620));
	all_colidables.push_back(new single_barrier(0.0,600.0,300.0,900.0));
	all_colidables.push_back(new single_barrier(900.0,600.0,1200.0,900.0));
	
	all_colidables.push_back(new square_barriers(400.0,580.0,1220.0,600));
	all_colidables.push_back(new single_barrier(300.0,900.0,0.0,1200.0));
	all_colidables.push_back(new single_barrier(1200.0,900.0,900.0,1200.0));
	
	all_colidables.push_back(new square_barriers(000.0,880.0,820.0,900));
	all_colidables.push_back(new single_barrier(0.0,1200.0,300.0,1500.0));
	all_colidables.push_back(new single_barrier(900.0,1200.0,1200.0,1500.0));
	
	all_colidables.push_back(new square_barriers(400.0,1180.0,1220.0,1200));
	all_colidables.push_back(new single_barrier(300.0,1500.0,0.0,1800.0));
	all_colidables.push_back(new single_barrier(1200.0,1500.0,900.0,1800.0));
	
	all_colidables.push_back(new square_barriers(000.0,1480.0,820.0,1500));
	all_colidables.push_back(new single_barrier(0.0,1800.0,300.0,2100.0));
	all_colidables.push_back(new single_barrier(900.0,1800.0,1200.0,2100.0));
	
	all_colidables.push_back(new square_barriers(400.0,1780.0,1220.0,1800));
	all_colidables.push_back(new square_barriers(000.0,2080.0,820.0,2100));
	//all_colidables.push_back(new single_barrier(0.0,800.0,1600.0,200.0));
	laps=4;
	printf("map3\n");
		
	road.push_back(new checkpoint(820.0,1480.0,1220.0,1500));
	road.push_back(new checkpoint(820.0,880.0,1220.0,900));
	road.push_back(new checkpoint(1200.0,0,1220.0,580));
	road.push_back(new checkpoint(1200.0,2620,1220.0,3000));
}
void map::update_frame()
{
	player1->update_frame(this);
}
v2d map::terrain_speed_change2(v2d pos, v2d v,float rotation)
{
	
	
	v2d new_vector = {v.length(),0};
	new_vector=new_vector.rotated(rotation+(3.14/2.0));
	v2d new_vector2 = new_vector*(-1);
	float procent=0.8;
	v2d ret1 = (v*procent)+(new_vector*(1-procent));
	v2d ret2 = (v*procent)+(new_vector2*(1-procent));
	ret1 = ret1*0.99;
	ret2 = ret2*0.99;
	if(ret1.length()>=ret2.length())
		return ret1;
	else
		return ret2;
}
map::~map()
{
	for(int i =all_colidables.size()-1; i >=0;i--)
	{
		delete all_colidables[i];
		all_colidables.pop_back();
	}
	for(int i =road.size()-1; i >=0;i--)
	{
		delete road[i];
		road.pop_back();
	}
	delete player1;
}
bool map::check_win() {if(player1->score>=(laps*road.size())) return true; return false;}







