#include <allegro5/allegro5.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_image.h>
#include "menus.h"

bool square_button::is_inside(v2d a)
{
	if(between1(hitbox.p1.x,hitbox.p2.x,a.x))
		if(between1(hitbox.p1.y,hitbox.p2.y,a.y))
			return true;
	return false;
}
void square_button_text::draw_at (v2d pos)
{
	v2d size = hitbox.p2-hitbox.p1;
	ALLEGRO_COLOR color;
	if(highlight)
	{
		color=al_map_rgb(255,0,0);
	}else
	{
		color=al_map_rgb(255,120,0);
	}
	al_draw_filled_rectangle(pos.x,pos.y,pos.x+size.x,pos.y+size.y,color);
	v2d tmp;
	tmp.y=al_get_font_line_height(font);
	tmp.y=(size.y-tmp.y)/2;
	tmp.x=al_get_text_width(font,text);
	tmp.x=(size.x-tmp.x)/2;
    al_draw_text(font,al_map_rgb(255,255,255),pos.x+tmp.x,pos.y+tmp.y, 0, text);
}
square_button_text::square_button_text(v2d p1, v2d p2, ALLEGRO_FONT* _font,const char * _text,const char *_bname)
{
	bname=_bname;
	hitbox = {p1,p2};
	font=_font;
	text=_text;
	highlight=false;
}

void square_button_image::draw_at(v2d pos)
{
	v2d size = hitbox.p2-hitbox.p1;
	al_draw_scaled_rotated_bitmap(image, 0 ,0 ,  
									pos.x,pos.y, 
									size.x/al_get_bitmap_width(image),
									size.y/al_get_bitmap_height(image),
									0,0);
	if(highlight)
	{
	al_draw_filled_rectangle(pos.x,pos.y,pos.x+size.x,pos.y+size.y,al_map_rgba(255,120,0,0.2));
	}
}
square_button_image::square_button_image(v2d p1, v2d p2, ALLEGRO_BITMAP* _image,const char *_bname)
{
	bname=_bname;
	image=_image;
	hitbox={p1,p2};
	highlight=false;
}

void menu::draw_buttons()
{
	for(int i = 0  ; i < buttons.size();i++)
	{
		buttons[i]->draw();
	}
}
const char *menu::check_highlighted(v2d cursor)
{
	for(int i = 0  ; i < buttons.size();i++)
	{
		if(buttons[i]->is_inside(cursor))
		{
			if(last_highlighted!=-1) buttons[last_highlighted]->hover(0);
			last_highlighted=i;
			buttons[i]->hover(1);
			return buttons[i]->bname;
		}
	}
	if(last_highlighted!=-1) buttons[last_highlighted]->hover(0);
	last_highlighted=-1;
	return NULL;
}
void menu::draw()
{
	draw_background();
	draw_buttons();
}

























