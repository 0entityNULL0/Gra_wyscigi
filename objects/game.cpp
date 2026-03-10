#include "game.h"
#include "v2d.h"
#include <iostream>

map *loadmap(int nr,ALLEGRO_FONT * font,ALLEGRO_BITMAP * image)
{
	if(nr==0) return new map1(font,image);
	if(nr==1) return new map2(font,image);
	if(nr==2) return new map3(font,image);
	return new map1(font,image);
}

int game::run_game()
{
	if(start_allegro()==1) return 1;
	printf("succesfully started allegro\n");
	if(load_assets()==1) return 1;
	printf("succesfully loaded assets\n");
	
	board_being_played = false;
	game_paused = false;
	current_menu = 0;
	bool didnt_quit=true;
	
	bool refresh_screen=true;
	bool escp_down=false;
	bool escp_clicked=false;
	
	v2d current_mouse_pos={0,0};
	bool mouse_button_down=false;
	const char * clicked_button=NULL;
	mapa= NULL;
	
	int chosen_map=0;
	int chosen_car=0;
	
	al_start_timer(timer);
	while(didnt_quit)
	{
		ALLEGRO_EVENT event;
		al_wait_for_event(queue, &event);
		if(event.type == ALLEGRO_EVENT_TIMER)
		{
			if(!game_paused&&board_being_played)
			{
				mapa->update_frame();
				if(mapa->check_win())
				{
					menus[5]=new win_menu(font,mapa->player1->time);
					current_menu=5;
					game_paused=false;
					board_being_played=false;
				}
			}
			refresh_screen=true;
		}else if(event.type == ALLEGRO_EVENT_MOUSE_AXES )////////////////////////////////////////////////////////////////////////////////////
		{
			refresh_screen=true;
			ALLEGRO_MOUSE_STATE mstate;
			al_get_mouse_state(&mstate);
			current_mouse_pos.x=mstate.x;
			current_mouse_pos.y=mstate.y;
			if(!board_being_played||game_paused)
				menus[current_menu]->check_highlighted(current_mouse_pos);
		
		}else if(event.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN || event.type == ALLEGRO_EVENT_MOUSE_BUTTON_UP)/////////////////////
		{
			ALLEGRO_MOUSE_STATE mstate;
			al_get_mouse_state(&mstate);
			if((mstate.buttons&1)==0)
			{
				mouse_button_down=false;
				
			}else
			{
				if(mouse_button_down==false)
				{
					if(!board_being_played||game_paused){clicked_button=menus[current_menu]->check_highlighted(current_mouse_pos);refresh_screen=true;}
					mouse_button_down=true;
				}
			}
		}else if(event.type ==ALLEGRO_EVENT_KEY_DOWN||event.type ==ALLEGRO_EVENT_KEY_UP)////////////////////////////////
		{
			ALLEGRO_KEYBOARD_STATE ks;
			al_get_keyboard_state(&ks);
			if(board_being_played)
			{
				if(!al_key_down(&ks, ALLEGRO_KEY_ESCAPE))
				{
					escp_down=false;
				}else
				{
					if(escp_down==false)
					{
						escp_down=true;
						escp_clicked=true;
					}
				}if(al_key_down(&ks, ALLEGRO_KEY_UP))
				{
					if(!al_key_down(&ks, ALLEGRO_KEY_DOWN))
					 mapa->player1->is_accelerating=1;
					else mapa->player1->is_accelerating=0;
					
				}else if(al_key_down(&ks, ALLEGRO_KEY_DOWN))
					mapa->player1->is_accelerating=-1;
				else mapa->player1->is_accelerating=0;
				
				if(al_key_down(&ks, ALLEGRO_KEY_LEFT))
				{
					if(!al_key_down(&ks, ALLEGRO_KEY_RIGHT))
					mapa->player1->is_turning=-1;
					else mapa->player1->is_turning=0;
					
				}else if(al_key_down(&ks, ALLEGRO_KEY_RIGHT))
					mapa->player1->is_turning=1;
				else mapa->player1->is_turning=0;
			}
				
		}else if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE)
		{
			didnt_quit=false;
		}
		if(clicked_button)
		{
			if(!board_being_played)
			{
				if(current_menu==0)
				{
					if(char_eq2(clicked_button,"start\0")) current_menu=1;
					if(char_eq2(clicked_button,"informacje\0")) current_menu=4;
					if(char_eq2(clicked_button,"wyjdz\0")) {didnt_quit=false; }
				}else if(current_menu==1)
				{
					if(char_eq2(clicked_button,"level1\0")) {current_menu=2;chosen_map=0;}
					if(char_eq2(clicked_button,"level2\0")) {current_menu=2;chosen_map=1;}
					if(char_eq2(clicked_button,"level3\0")) {current_menu=2;chosen_map=2;}
					if(char_eq2(clicked_button,"powrot\0")) current_menu=0;
				}else if(current_menu==2)
				{
					if(char_eq2(clicked_button,"car1\0")) {current_menu=3;chosen_car=0; board_being_played=true; game_paused=false;
						mapa= loadmap(chosen_map,font,player_models[chosen_car]);}
					if(char_eq2(clicked_button,"car2\0")) {current_menu=3;chosen_car=1; board_being_played=true; game_paused=false;
						mapa= loadmap(chosen_map,font,player_models[chosen_car]);}
					if(char_eq2(clicked_button,"car3\0")) {current_menu=3;chosen_car=2; board_being_played=true; game_paused=false;
						mapa= loadmap(chosen_map,font,player_models[chosen_car]);}
					if(char_eq2(clicked_button,"powrot\0")) current_menu=1;
				}else if(current_menu==4)
				{
					if(char_eq2(clicked_button,"powrot\0")) current_menu=0;
				}else if(current_menu==5)
				{
					if(char_eq2(clicked_button,"powrot\0")) {current_menu=0; delete menus[5]; menus[5]=NULL;}
				}else current_menu=0;
			}else
			{
				if(game_paused)
				{
					if(char_eq2(clicked_button,"kontynuuj\0")) {game_paused=false;}
					if(char_eq2(clicked_button,"restartuj\0")) { delete mapa;mapa=NULL; printf("a\n");mapa=loadmap(chosen_map,font,player_models[chosen_car]);game_paused=false;}
					if(char_eq2(clicked_button,"koniec\0")) {delete mapa;mapa=NULL; current_menu=0;board_being_played=false; game_paused=false;}
				}
			}
			clicked_button=NULL;
			refresh_screen=true;
		}
		
		if(escp_clicked)
		{
			if(board_being_played){
				game_paused=!game_paused;
				refresh_screen=true;
			}
			escp_clicked=false;
		}
		
		if(refresh_screen && al_is_event_queue_empty(queue))
		{
			draw();
			refresh_screen=false;
			al_flip_display();
		}
	}
	unload_all();
	return 0;
	
}

int game::start_allegro()
{
	if(!al_init()) {printf("error al_init\n"); return 1;}	
	if(!al_install_keyboard()) {printf("error al_install_keyboard\n"); return 1;}	
	if(!al_init_image_addon()) {printf("error al_init_image_addon\n"); return 1;}	
	if(!al_init_primitives_addon()) {printf("error al_init_primitives_addon\n"); return 1;}	
	if(!al_install_mouse()) {printf("error al_install_mouse\n"); return 1;}	
	timer = al_create_timer(1.0 / 30.0);
	if(!timer) {printf("error making timer\n"); return 1;}	
	queue = al_create_event_queue();
	if(!queue) {printf("error making queue\n"); return 1;}	
	display = al_create_display(screenx, screeny);
	if(!display) {printf("error making display\n"); return 1;}	
	font = al_create_builtin_font();
	if(!font) {printf("error making font\n"); return 1;}
	
	al_register_event_source(queue, al_get_keyboard_event_source());
	al_register_event_source(queue, al_get_mouse_event_source()); 
	al_register_event_source(queue, al_get_display_event_source(display));
	al_register_event_source(queue, al_get_timer_event_source(timer));
	return 0;
}

int game::load_assets()
{
	ALLEGRO_BITMAP* load_img;
	load_img=al_load_bitmap("images/tank.png");
	if(!load_img) {printf("error loading car1\n"); return 1;}
	player_models.push_back(load_img);
	
	load_img=al_load_bitmap("images/taxi.png");
	if(!load_img) {printf("error loading car2\n"); return 1;}
	player_models.push_back(load_img);
	
	load_img=al_load_bitmap("images/tractor.png");
	if(!load_img) {printf("error loading car3\n"); return 1;}
	player_models.push_back(load_img);
	
	if(!font) {printf("error making menus (no font)\n"); return 1;}
	menus.push_back(new main_menu(font));
	menus.push_back(new level_selct_menu(font));
	menus.push_back(new car_select_menu(font,player_models[0],player_models[1],player_models[2]));
	menus.push_back(new in_game_menu(font));
	menus.push_back(new info_menu(font));
	menus.push_back(new info_menu(NULL));
	
	return 0;
	
}



void game::draw()
{
	al_clear_to_color(al_map_rgb(0, 0, 0));
	if(board_being_played)
	{
		draw_board();
		if(game_paused)
			menus[3]->draw();
	}else
	{
		menus[current_menu]->draw();
	}
}
void game::draw_board()
{
	v2d offset={screenx/2,screeny/2};
	offset=offset-mapa->player1->position;
	mapa->draw_offset(offset);
}

void game::unload_all()
{
	for(int i =menus.size()-1; i >=0;i--)
	{
		if(menus[i])
			delete menus[i];
		menus.pop_back();
	}
	for(int i =player_models.size()-1; i >=0;i--)
	{
		al_destroy_bitmap(player_models[i]);
		player_models.pop_back();
	}
	if(font) {al_destroy_font(font);font=NULL;}
	//if(display){al_destroy_display(display);font=NULL;}
	if(timer){al_destroy_timer(timer);timer=NULL;}
	if(queue){al_destroy_event_queue(queue);queue=NULL;}
	if(mapa!=NULL) 
	{
		delete mapa;
		mapa=NULL;
	}
	
}
