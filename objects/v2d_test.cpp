	#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <iostream>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include "v2d.h"
#include <math.h>

void draw(v2d a,ALLEGRO_COLOR color)
{
			al_draw_line(400,400,400+a.x,400+a.y,color, 2);
}
void draw_from(v2d a, v2d b, ALLEGRO_COLOR color)
{
	
			al_draw_line(b.x,b.y,b.x+a.x,b.y+a.y,color, 2);
}

int main()
{
	al_init();	
	al_install_keyboard();
	al_init_image_addon();
	al_init_primitives_addon();
	if(!al_install_mouse()) printf("false");
	ALLEGRO_TIMER* timer = al_create_timer(1.0 / 30.0);
	ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
	ALLEGRO_DISPLAY* disp = al_create_display(800, 800);
	ALLEGRO_FONT* font = al_create_builtin_font();
	ALLEGRO_KEYBOARD_STATE ks;
	
	al_register_event_source(queue, al_get_keyboard_event_source());
	al_register_event_source(queue, al_get_display_event_source(disp));
	al_register_event_source(queue, al_get_timer_event_source(timer));
	al_register_event_source(queue, al_get_mouse_event_source()); 
	bool redraw = true;
	ALLEGRO_EVENT event;
	int mousex=0;
	int mousey=0;
	al_start_timer(timer);
	int g = 0;
	bool clicked = false;
	bool bmouse = false;
	int step=0;
	v2d a1={0,0},b1={0,0};
	v2d a2={0,0},b2={0,0};
	line hitbox;
	v2d tmp;
	err_v2d hitline;
	v2d v;
	err_v2d ab;			
	err_v2d point;
	err_v2d point2;
	v2d bounced;
	int TESTX=100;
	v2d rotated2;
	while(1)
	{
		
		clicked=false;
		al_wait_for_event(queue, &event);
		if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE)
		{
			break;
		}else if(event.type == ALLEGRO_EVENT_MOUSE_AXES ||event.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN ||event.type == ALLEGRO_EVENT_MOUSE_BUTTON_UP){
		
		ALLEGRO_MOUSE_STATE mstate;
			al_get_mouse_state(&mstate);
			mousex = mstate.x;
			mousey = mstate.y;
			if((mstate.buttons&1)==0)
			{
				bmouse=false;
				
			}else
			{
				if(bmouse==false)
				{
					clicked=true;
					bmouse=true;
				}
			}
			redraw = true;
		}
			
		if(clicked==true)
		{
			clicked=false;
			if(step==0)
			{
				a1.x=((float)mousex);
				a1.y=((float)mousey);
				step++;
			}else if(step==1)
			{
				a2.x=((float)mousex);
				a2.y=((float)mousey);
				step++;
			}else if(step==2)
			{
				b1.x=((float)mousex);
				b1.y=((float)mousey);
				step++;
			}else if(step==3)
			{
				b2.x=((float)mousex);
				b2.y=((float)mousey);
				
				hitbox={a1,a2};
				tmp=a2-a1;
				
				hitline.error= !tmp.can_ab(a1);
				if(!hitline.error)
					hitline.vec = tmp.get_ab(a1);	
				if(!hitline.error)
				printf("ha=%f,hb=%f\n",hitline.vec.x,hitline.vec.y);	
				v  = b2-b1;
				ab.error= !v.can_ab(b1);
				if(!ab.error)
					ab.vec = v.get_ab(b1);		
				if(!ab.error)
				printf("a=%f,b=%f\n",ab.vec.x,ab.vec.y);	
				point = is_touching(hitbox, hitline, b1, v, ab);
				if( point.error==false)
				{
					bounced=bounce({a1,a2},v,1);
					rotated2=tmp.rotated(get_angle({a1,a2}));
				}
				point2 = intersect_yab(TESTX,ab);
				step++;
			
			}else if(step==4)
			{
				step=0;
			}
		}
			
			
		if(redraw && al_is_event_queue_empty(queue))
		{
			 
			al_clear_to_color(al_map_rgb(0, 0, 0));
			
			
			
			if(step==1)
			{
				al_draw_line(a1.x,a1.y,mousex,mousey,al_map_rgb_f(0, 1, 0), 1);
				al_draw_textf(font, al_map_rgb(255, 255, 255), 0, 60, 0, "a: x1=%f,y1=%f",a1.x,a1.y);
			}if(step==2)
			{
				al_draw_line(a1.x,a1.y,a2.x,a2.y,al_map_rgb_f(0, 1, 0), 1);
				al_draw_textf(font, al_map_rgb(255, 255, 255), 0, 60, 0, "a: x1=%f,y1=%f  | x2 =%f,y2=%f",a1.x,a1.y,a2.x,a2.y);
			}if(step==3)
			{
				al_draw_line(a1.x,a1.y,a2.x,a2.y,al_map_rgb_f(0, 1, 0), 1);
				al_draw_line(b1.x,b1.y,mousex,mousey,al_map_rgb_f(1, 0, 0), 1);
				al_draw_textf(font, al_map_rgb(255, 255, 255), 0, 60, 0, "a: x1=%f,y1=%f  | x2 =%f,y2=%f",a1.x,a1.y,a2.x,a2.y);
				al_draw_textf(font, al_map_rgb(255, 255, 255), 0, 80, 0, "a: x1=%f,y1=%f",b1.x,b1.y);
			}if(step==4)
			{
				al_draw_line(a1.x,a1.y,a2.x,a2.y,al_map_rgb_f(0, 1, 0), 1);
				al_draw_line(b1.x,b1.y,b2.x,b2.y,al_map_rgb_f(1, 0, 0), 1);
				al_draw_line(TESTX,0,TESTX,800,al_map_rgb_f(0, 1, 0), 1);
				if(!point.error)
				{
					al_draw_filled_rectangle(point.vec.x-2, point.vec.y-2, point.vec.x + 2, point.vec.y + 2, al_map_rgb_f(0, 0, 1));
					al_draw_line(point.vec.x, point.vec.y, point.vec.x +bounced.x, point.vec.y + bounced.y, al_map_rgb_f(0, 0.5, 0.5),2);
					//v2d rotated1=v.rotated(get_angle({a1,a2}));
					//draw_from(rotated1,point.vec,al_map_rgb_f(0.5, 0.5, 0));
					al_draw_textf(font, al_map_rgb(255, 255, 255), 0, 140, 0, "rotation: %f (%f)",get_angle({a1,a2}), (get_angle({a1,a2})*360)/(2*M_PI));
					
					draw_from(rotated2,{300,300},al_map_rgb_f(0, 0.8, 0));
					//draw_from(rotated1,{300,300},al_map_rgb_f(0.5, 0, 0));
					
				}	
				if(!point2.error)
					al_draw_filled_rectangle(point2.vec.x-2, point2.vec.y-2, point2.vec.x + 2, point2.vec.y + 2, al_map_rgb_f(0, 0, 1));
					
				al_draw_textf(font, al_map_rgb(255, 255, 255), 0, 60, 0, "a: x1=%f,y1=%f  | x2 =%f,y2=%f",a1.x,a1.y,a2.x,a2.y);
				al_draw_textf(font, al_map_rgb(255, 255, 255), 0, 80, 0, "b: x1=%f,y1=%f  | x2 =%f,y2=%f",b1.x,b1.y,b2.x,b2.y);
				if(!point.error)
					al_draw_textf(font, al_map_rgb(255, 255, 255), 0, 100, 0, "point x=%f,y=%f",point.vec.x,point.vec.y);
				else
					al_draw_textf(font, al_map_rgb(255, 255, 255), 0, 100, 0, "point: no");
					
				if(!point2.error)
					al_draw_textf(font, al_map_rgb(255, 255, 255), 0, 120, 0, "point2 x=%f,y=%f",point2.vec.x,point2.vec.y);
				else
					al_draw_textf(font, al_map_rgb(255, 255, 255), 0, 120, 0, "point2: no");
			
			}if(step==0)
			{
				
			}
			al_draw_textf(font, al_map_rgb(255, 255, 255), 0, 20, 0, "speed: x=%d",mousex);
			al_draw_textf(font, al_map_rgb(255, 255, 255), 0, 40, 0, "speed: y=%d",mousey);
				
			al_flip_display();

			redraw = false;
		}
	}

	al_destroy_font(font);
	al_destroy_display(disp);
	al_destroy_timer(timer);
	al_destroy_event_queue(queue);

	
	return 0;
}
