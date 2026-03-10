
#include "player.h"
#include "colidables.h"

#include "v2d.h"

const barrier *player::check_collision(map * game_info,float stored_momentum) const
{
	v2d current_range = v*stored_momentum;
	const barrier * closest_to_collide = NULL;
	float closest_distance = -1;
	err_v2d cross_point;
	//sprawdzam czy predkosc jest rownolegla do osi y, bo wtedy uzywan innej kolizji
	err_v2d ab;
	bool will_use_ab=current_range.can_ab(position);
	ab.error=!will_use_ab;
	if(will_use_ab)
	{
		ab.vec=current_range.get_ab(position);
	}
	for(int i = 0 ; i < game_info->all_colidables.size();i++)
	{
		colidables *tmp=game_info->all_colidables[i];
		for(int j = 0; j < tmp->get_barriers_size(); j++)
		{
			const barrier *checked = tmp->get_barrier(j);
			if(!will_use_ab)
			{
				if(checked->get_can_hitline()==true)
				{
					cross_point=is_touching_playery(checked->get_hitbox(),checked->get_hitline(),position,current_range);
				}
				else 
				{
					cross_point=err_v2d(true,0,0);
				}
			}else
			{
				if(checked->get_can_hitline()==true)
				{
					cross_point=is_touching(checked->get_hitbox(),checked->get_hitline(),position,current_range,ab);
				}
				else
				{
					cross_point=is_touching_barriery(checked->get_hitbox(),checked->get_hitline(),position,current_range,ab);
				}
			}
			if(cross_point.error==false)
			{
				if(closest_distance==-1)
				{
					closest_distance=distance(position,cross_point.vec);
					closest_to_collide=checked;
				}else if(closest_distance>distance(position,cross_point.vec))
				{
					closest_distance=distance(position,cross_point.vec);
					closest_to_collide=checked;
				}
			}
		}
	}
	
	return closest_to_collide;
}

	
void player::update_frame(map * game_info)
{
	time++;
	rotate(turning_speed*is_turning);
	
	printf("a%f\n",v.length());
	printf("a%f,%f\n",v.x,v.y);
	v=game_info->terrain_speed_change(position,v,rotation);
	printf("b%f\n",v.length());
	printf("b%f,%f\n",v.x,v.y);
	if(is_accelerating==1)
	{
		add_speed({sin(rotation)*acceleration_speed,cos(rotation)*acceleration_speed});
	}else if(is_accelerating==-1)
	{
		add_speed({((float)sin(rotation))*acceleration_speed*-0.5,((float)cos(rotation))*acceleration_speed*-0.5});
	}
	printf("c%f\n",v.length());
	printf("c%f,%f\n",v.x,v.y);
	if(v.x!=0||v.y!=0)
	move(game_info);
}	

void player::move(map * game_info)
{
	float stored_momentum = 1.0;
	//symuluje ruch w następnej klatce. sprawdzam czy koliduje z jakas bariera i jesli tak to z jaka najblizsza
	const barrier * closest_to_collide = NULL;
	do
	{
		closest_to_collide = NULL;
		closest_to_collide = check_collision(game_info,stored_momentum);
		
		if(closest_to_collide!=NULL)
		{
			err_v2d colision_point;
			if(closest_to_collide->get_can_hitline())
			{
				if(v.can_ab(position))
				{
					err_v2d tmp = err_v2d(false,v.get_ab(position).x,v.get_ab(position).y);
					colision_point=is_touching(closest_to_collide->get_hitbox(),closest_to_collide->get_hitline(),position,v,tmp);
				}else
					colision_point=is_touching_playery(closest_to_collide->get_hitbox(),closest_to_collide->get_hitline(),position,v);
			}else
			{
				err_v2d tmp = err_v2d(false,v.get_ab(position).x,v.get_ab(position).y);
				colision_point=is_touching_barriery(closest_to_collide->get_hitbox(),closest_to_collide->get_hitline(),position,v,tmp);
			}
			stored_momentum=move_till_collision(closest_to_collide,colision_point.vec,stored_momentum,
			game_info->road[score%game_info->road.size()]);
		}
			
			
	}while(closest_to_collide!=NULL);
			v2d temp_vec = {v.x*stored_momentum,v.y*stored_momentum};
			if(game_info->road[score%game_info->road.size()]->did_pass(position,temp_vec)) score++;
				position.x+=(v.x*stored_momentum);
				position.y+=(v.y*stored_momentum);
		
		
}
float player::move_till_collision(const barrier *c_object, v2d collision_point,float stored_momentum, checkpoint * tch)
{
	v2d current_velocity=v*stored_momentum;
	float distance_passed = distance(position,collision_point);
	float new_stored_momentum = (1-(distance_passed/current_velocity.length()))*stored_momentum;
	v2d new_velocity = bounce(c_object->get_hitbox(),v,c_object->get_bounce());
	if( tch->did_pass(position,collision_point-position) )
		score++;
	v2d new_position =collision_point-position;
	float tmp = new_position.length();
	if(!isnan(tmp))
	{
		v2d to_remove =new_position;
		to_remove.x =to_remove.x/tmp;
		to_remove.y =to_remove.y/tmp;
		if(!isnan(to_remove.x))
			new_position.x = new_position.x - to_remove.x;
		if(!isnan(to_remove.y))
			new_position.y = new_position.y - to_remove.y;
	}
	
	new_position = position+new_position;
	position=new_position;
	v=new_velocity;	
	return new_stored_momentum;
}

void player::draw()
{
	draw_at(position);
}
void player::draw_at(v2d offset)
{
	al_draw_scaled_rotated_bitmap(model, al_get_bitmap_width(model)/2,al_get_bitmap_height(model)/2,  
									offset.x,offset.y, 
									((float)sizex)/al_get_bitmap_height(model),
									((float)sizey)/al_get_bitmap_width(model),
									-1*(rotation+(3.14/2)),0);
}
void player::draw_offset(v2d offset)
{
	draw_at(offset+position);
}

