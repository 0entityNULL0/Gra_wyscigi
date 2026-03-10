#include "v2d.h"
#include <math.h>
#include <iostream>
v2d v2d::rotated(float angle) const
{
	v2d ret;
	ret.x = (this->x*cos(angle))+(this->y*sin(angle));
	ret.y = (this->y*cos(angle))-(this->x*sin(angle));
	return ret;
}
bool v2d::can_ab(v2d pos) const
{
	if(x==0) return false;
	float a=y/x;
	if(isnan(a)) return false;
	return true;
	
}
v2d v2d::get_ab(v2d pos) const
{
	if(x==0) return {0,0};
	v2d ret;
	ret.x=y/x;
	ret.y=(pos.y)-ret.x*pos.x;
	return ret;
}	

float v2d::length() const
{
	return sqrt((x*x)+(y*y));
}

err_v2d where_intersect_ab(v2d ab1,v2d ab2)
{
	if(ab1.x == ab2.x) return err_v2d(true,0,0);
	float a = ab1.y-ab2.y;
	float b = ab2.x-ab1.x;
	a = a/b;
	if(isnan(a)) return err_v2d(true,0,0);
	b=ab1.x*a+ab1.y;
	return err_v2d(false,a,b);
}

err_v2d intersect_yab(float x, err_v2d ab1)
{
	if(ab1.error==false)
		return { false, x, (x*ab1.vec.x)+ab1.vec.y }; 
	return ab1;
}
err_v2d where_cross(line hitbox, err_v2d hitline, v2d pos, v2d v, err_v2d ab)
{
	if(hitline.error)
	{
		if(ab.error) return err_v2d(true,0,0);
		else
		{
			return intersect_yab(hitbox.p1.x,ab);
		}
	}else
	{
		if(ab.error)
		{
			return intersect_yab(pos.x,hitline);
		}else
		{
			return where_intersect_ab(hitline.vec,ab.vec);
		}
	}
}
bool between1(float a,float b, float c)
{
	if(c==a||c==b) {return true;}
	if(a>b){
		if(c>a || c<b) {return false; }
	}
	else if(c<a || c>b) {return false; }
	return true;
		
}


bool between1(int a,int b, int c)
{
	if(c==a||c==b) {return true;}
	if(a>b){
		if(c>a || c<b) {return false; }
	}
	else if(c<a || c>b) {return false; }
	return true;
		
}

err_v2d is_touching(line hitbox, err_v2d hitline, v2d pos, v2d v, err_v2d ab)
{
	err_v2d tmp = where_cross(hitbox, hitline, pos, v, ab);
	if(tmp.error==true) return tmp;
	if(between1(hitbox.p1.x,hitbox.p2.x,tmp.vec.x))
	{
		if(between1(hitbox.p1.y,hitbox.p2.y,tmp.vec.y))
		{
			if(distance(pos,tmp.vec)<=v.length()) 
			{
				v2d pos2= pos+v;
				if(between1(pos.y,pos2.y,tmp.vec.y)) 
				{
					if(between1(pos.x,pos2.x,tmp.vec.x)) 
					return tmp;
				}
			}
		}
	}
	tmp.error=true;
	return tmp;
}



float distance(v2d p1,v2d p2)
{
	float a=p1.x-p2.x;
	a=a*a;
	float b=p1.y-p2.y;
	b=b*b;
	return sqrt(a+b);
	
}

err_v2d is_touching_barriery(line hitbox, err_v2d hitline, v2d pos, v2d v, err_v2d ab)
{
	if(v.can_ab(pos)==false) return err_v2d(false,0,0);
	err_v2d tmp = intersect_yab(hitbox.p1.x,ab);
	if(tmp.error==true) return tmp;
	if(between1(hitbox.p1.x,hitbox.p2.x,tmp.vec.x))
	{
		if(between1(hitbox.p1.y,hitbox.p2.y,tmp.vec.y))
		{
			v2d pos2= pos+v;
			if(between1(pos.y,pos2.y,tmp.vec.y)) 
			{
				if(between1(pos.x,pos2.x,tmp.vec.x)) 
				return tmp;
			}
		}
	}
	tmp.error=true;
	return tmp;
}

err_v2d is_touching_playery(line hitbox, err_v2d hitline, v2d pos, v2d v)
{
	if(hitline.error) return err_v2d(true,0,0);
	err_v2d tmp = intersect_yab(pos.x,hitline);
	if(tmp.error==true) return tmp;
	if(between1(hitbox.p1.x,hitbox.p2.x,tmp.vec.x))
	{
		if(between1(hitbox.p1.y,hitbox.p2.y,tmp.vec.y))
		{
			v2d pos2= pos+v;
			if(between1(pos.y,pos2.y,tmp.vec.y)) 
			{
				if(between1(pos.x,pos2.x,tmp.vec.x)) 
				return tmp;
			}
		}
	}
	tmp.error=true;
	return tmp;
	
}

float get_angle(line a)
{
	v2d tmp = {a.p2.x - a.p1.x,
				a.p2.y - a.p1.y };
	float c= (a.p2.x-a.p1.x)/tmp.length();
	if(tmp.y<0)
		return -acos(c);
	return acos(c);
}

v2d bounce(line a, v2d vec, float _bounce) 
{
	float angle=get_angle(a);
	vec=vec.rotated(angle);
	vec.y=-vec.y;
	vec=vec*_bounce;
	return vec.rotated(-angle);
}


bool char_eq2(const char * a,const char * b)
{
	int i = 0;
	while(a[i]!='\0'&&b[i]!='\0')
	{
		if(a[i]!=b[i]) return false;
		i++;
	}
		if(a[i]!=b[i]) return false;
		return true;
}














