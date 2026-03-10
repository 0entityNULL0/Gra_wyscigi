
#ifndef V2D_H
#define V2D_H


struct v2d
{
	float x;
	float y;
	v2d operator +(const v2d a) const 
	{
		return {this->x+a.x,this->y+a.y};
	}
	v2d operator -(const v2d a) const 
	{
		return {this->x-a.x,this->y-a.y};
	}
	
	v2d operator *(float a) const 
	{
		return {this->x*a,this->y*a};
	}
	v2d rotated(float angle) const;
	bool can_ab(v2d pos) const;
	v2d get_ab(v2d pos) const;
	float length() const;
	
};

struct err_v2d
{
	bool error;
	v2d vec;
	err_v2d()
	{
	}
	err_v2d(bool err, float a, float b)
	{
		error = err;
		vec = {a,b};
	}
};

struct line
{
	v2d p1;
	v2d p2;
};

err_v2d where_intersect_ab(v2d ab1,v2d ab2); //dla 2 lini zdefiniowanych argumentami a i b zwraca miejsce w którym się przetna

err_v2d intersect_yab(float x, err_v2d ab1); //dla lini zdefiniowanej argumentami a i b zwraca punkt w ktorym przetnie sie z linia rownolegla do osi y dla podanego x

err_v2d where_cross(line hitbox, err_v2d hitline, v2d pos, v2d v, v2d ab); 

err_v2d is_touching(line hitbox, err_v2d hitline, v2d pos, v2d v, err_v2d ab); 

err_v2d is_touching_barriery(line hitbox, err_v2d hitline, v2d pos, v2d v, err_v2d ab);

err_v2d is_touching_playery(line hitbox, err_v2d hitline, v2d pos, v2d v);

float get_angle(line a);


v2d bounce(line a, v2d vec,float _bounce);
bool between1(float a,float b, float c);
bool between1(int a,int b, int c);

float distance(v2d p1,v2d p2);


bool char_eq2(const char * a,const char * b);












#endif














