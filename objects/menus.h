
#ifndef MENUS_H
#define MENUS_H
#include "v2d.h"
#include <string>
#include <vector>
class button
{
protected:
	bool highlight;
public:
	const char *bname;
	virtual void draw_at(v2d pos){}
	virtual void draw(){}
	virtual bool is_inside(v2d a){ return false;}
	void hover(bool a){highlight=a;}
};
class square_button : virtual public button
{
	protected:
	line hitbox;
public:
	void draw() {draw_at(hitbox.p1);}
	bool is_inside(v2d a);
};
class square_button_text : virtual public square_button 
{
	protected:
	ALLEGRO_FONT* font;
	const char * text;
public:
	void draw_at(v2d pos);
	square_button_text(v2d p1, v2d p2, ALLEGRO_FONT* _font, const char * _text,const char *_bname);
};

class square_button_image : virtual public square_button 
{
	protected:
	ALLEGRO_BITMAP* image;
public:
	void draw_at(v2d pos);
	square_button_image(v2d p1, v2d p2, ALLEGRO_BITMAP* _image,const char *_bname);
};
class menu
{
protected:
	std::vector <button*> buttons;
	int last_highlighted;
public:
	virtual void draw_background() {}
	void draw_buttons();
	void draw();
	const char * check_highlighted(v2d cursor);
};

class main_menu : public menu
{
	ALLEGRO_FONT* font;
public:
	main_menu( ALLEGRO_FONT* _font)
	{
		font = _font;
		last_highlighted=-1;
		buttons.push_back(new square_button_text({400,200},{800,250},font,"start\0","start\0"));
		buttons.push_back(new square_button_text({400,300},{800,350},font,"informacje\0","informacje\0"));
		buttons.push_back(new square_button_text({400,400},{800,450},font,"wyjdz\0","wyjdz\0"));
	}
	void draw_background(){al_draw_text(font, al_map_rgb(255, 255, 255), 0, 0, 0, "main_menu");}
};

class car_select_menu : public menu
{
	ALLEGRO_FONT* font;
	ALLEGRO_BITMAP* image1;
	ALLEGRO_BITMAP* image2;
	ALLEGRO_BITMAP* image3;
public:
	car_select_menu( ALLEGRO_FONT* _font,ALLEGRO_BITMAP* _image1,ALLEGRO_BITMAP* _image2,ALLEGRO_BITMAP* _image3)
	{
		font = _font;
		image1=_image1;
		image2=_image2;
		image3=_image3;
		last_highlighted=-1;
		buttons.push_back(new square_button_image({100,150},{400,450},image1,"car1\0"));
		buttons.push_back(new square_button_image({450,150},{750,450},image2,"car2\0"));
		buttons.push_back(new square_button_image({800,150},{1100,450},image3,"car3\0"));
		buttons.push_back(new square_button_text({100,500},{1100,600},font,"powrot\0","powrot\0"));
	}
	void draw_background(){al_draw_text(font, al_map_rgb(255, 255, 255), 0, 0, 0, "car_select_menu");}
};

class level_selct_menu : public menu
{
	ALLEGRO_FONT* font;
public:
	level_selct_menu( ALLEGRO_FONT* _font)
	{
		font = _font;
		last_highlighted=-1;
		buttons.push_back(new square_button_text({100,150},{400,450},font,"level1\0","level1\0"));
		buttons.push_back(new square_button_text({450,150},{750,450},font,"level2\0","level2\0"));
		buttons.push_back(new square_button_text({800,150},{1100,450},font,"level3\0","level3\0"));
		buttons.push_back(new square_button_text({100,500},{1100,600},font,"powrot\0","powrot\0"));
	}
	void draw_background(){al_draw_text(font, al_map_rgb(255, 255, 255), 0, 0, 0, "level_selct_menu");}
};

class in_game_menu : public menu
{
	ALLEGRO_FONT* font;
public:
	in_game_menu( ALLEGRO_FONT* _font)
	{
		font = _font;
		last_highlighted=-1;
		buttons.push_back(new square_button_text({400,200},{800,250},font,"kontynuuj\0","kontynuuj\0"));
		buttons.push_back(new square_button_text({400,300},{800,350},font,"restartuj\0","restartuj\0"));
		buttons.push_back(new square_button_text({400,400},{800,450},font,"koniec\0","koniec\0"));
	}
	void draw_background(){al_draw_text(font, al_map_rgb(255, 255, 255), 0, 0, 0, "in_game_menu");}
};
class info_menu : public menu
{
	ALLEGRO_FONT* font;
public:
	info_menu( ALLEGRO_FONT* _font)
	{
		font = _font;
		last_highlighted=-1;
		buttons.push_back(new square_button_text({100,500},{1100,600},font,"powrot\0","powrot\0"));
	}
	void draw_background(){
			al_draw_text(font, al_map_rgb(255, 255, 255), 150, 300, 0, "Autor: Marcin Przedwojewski");
			al_draw_text(font, al_map_rgb(255, 255, 255), 150, 320, 0, "Sterowanie poczas gry:");
			al_draw_text(font, al_map_rgb(255, 255, 255), 150, 340, 0, "strzałka w gore - jedz do przodu");
			al_draw_text(font, al_map_rgb(255, 255, 255), 150, 360, 0, "strzałka w dol - jedz do tylu");
			al_draw_text(font, al_map_rgb(255, 255, 255), 150, 380, 0, "strzałka w lewo - skrec w lewo");
			al_draw_text(font, al_map_rgb(255, 255, 255), 150, 400, 0, "strzałka w prawo - skrec w prawo");
			al_draw_text(font, al_map_rgb(255, 255, 255), 150, 420, 0, "escape - otworz/zamknij menu");
			al_draw_text(font, al_map_rgb(255, 255, 255), 0, 0, 0, "in_game_menu");
		}
};

class win_menu : public menu
{
	int time;
	ALLEGRO_FONT* font;
public:
	win_menu( ALLEGRO_FONT* _font, int _time)
	{
		font = _font;
		time=_time;
		last_highlighted=-1;
		buttons.push_back(new square_button_text({100,500},{1100,600},font,"powrot\0","powrot\0"));
	}
	void draw_background(){
			al_draw_text(font, al_map_rgb(255, 255, 255), 150, 300, 0, "Wygrales!");
			al_draw_textf(font, al_map_rgb(255, 255, 255), 150, 320, 0, "twoj czas to: %f",time/30.0);
			al_draw_text(font, al_map_rgb(255, 255, 255), 0, 0, 0, "win_menu");
		}
};


#endif

