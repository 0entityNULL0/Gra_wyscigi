
#ifndef COLIDABLES_H
#define COLIDABLES_H
#include "v2d.h"
#include <vector>
#include <string>

class barrier
{
private:
	line hitbox;
	float bounce;
	err_v2d hitline;
	bool can_hitline;
public:
	barrier(v2d p1,v2d p2, float _bounce)
	{
		hitbox={p1,p2};
		bounce=_bounce;
		v2d tmp = p2-p1;
		can_hitline=tmp.can_ab(p1);
		hitline.error=!can_hitline;
		if(can_hitline) hitline.vec=tmp.get_ab(p1);
	}
	float get_bounce() const {return bounce;}
	err_v2d get_hitline() const {return hitline;}
	line get_hitbox() const {return hitbox;}
	bool get_can_hitline() const {return can_hitline;}
};

class colidables
{
protected:
	std::vector <barrier*> barriers;
	std::vector <const char*> subnames;
	std::string name;
	void add_barrier(v2d p1,v2d p2, float _bounce,const char* _name)
	{
		barriers.push_back(new barrier(p1,p2,_bounce));
		subnames.push_back(_name);
	}
public:
	~colidables(){
		for(int i =barriers.size()-1; i >=0;i--)
		{
			delete barriers[i];
			barriers.pop_back();
		}
	}
	int get_barriers_size() const 
	{
		return barriers.size();
	}
	const barrier* get_barrier(int a)const 
	{
		return barriers[a];
	}
	const std::string get_barrier_name(int a) const 
	{
		std::string ret;
		ret=subnames[a];
		return ret;
	}
	const std::string get_name(int a) const 
	{
		std::string ret;
		ret=name;
		return ret;
	}
	
};

class map_barriers : public colidables
{
public:
	map_barriers(float x,float y)
	{
		
		add_barrier({0,0},{0,y},0.7,"map_barrier_left\0");
		add_barrier({0,y},{x,y},0.7,"map_barrier_bottom\0");
		add_barrier({x,y},{x,0},0.7,"map_barrier_right\0");
		add_barrier({x,0},{0,0},0.7,"map_barrier_top\0");
	}
	
};





class square_barriers : public colidables
{
public:
	square_barriers(float x1,float y1,float x2,float y2)
	{
		
		add_barrier({x1,y1},{x1,y2},0.7,"square_barrier_left\0");
		add_barrier({x1,y2},{x2,y2},0.7,"square_barrier_bottom\0");
		add_barrier({x2,y2},{x2,y1},0.7,"square_barrier_right\0");
		add_barrier({x2,y1},{x1,y1},0.7,"square_barrier_top\0");
	}
	
};


class single_barrier : public colidables
{
public:
	single_barrier(float x1,float y1,float x2,float y2)
	{
		
		add_barrier({x1,y1},{x2,y2},0.7,"single_barrier\0");
	}
	
};































#endif
