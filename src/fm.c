/* 
 * Written by Peromaz 
 * This is meant to be a very simple file manager for unix based operating systems, although only tested on linux so far. 
 * If you see any bugs throughout the project, improvements to make, or just general inqueries related to the project, please email me at
 * peromaz@proton.me
 */
#include "ui.h"
#include "menu.h"
//#include "statemachine.h"


/* Intializing the Previous, Current and Next Windows and Menus */
WINDOW *cwd_win;
WINDOW *parent_win;
WINDOW *current_win;
WINDOW *preview_win;

Menu *parent_menu;
Menu *curr_menu;
Menu *preview_menu;

static size_t total_rows;
static size_t total_cols;

void init_ui(){
	cwd_win = init_cwd_win();	
	parent_win = init_parent_win(total_rows, total_cols);
	current_win = init_current_win(total_rows, total_cols);
	preview_win = init_preview_win(total_rows, total_cols);
}
void init_menus(){
	curr_menu = create_menu(".");
	parent_menu = create_menu("..");
	preview_menu = NULL;
}

void destroy_menus(){
	free_menu(curr_menu);	
	free_menu(parent_menu);
	if (preview_menu != NULL) free_menu(preview_menu);
}

void update_ui(){
	update_cwd_win(cwd_win);
	update_parent_win(parent_win);	
	update_current_win(current_win);
	if (preview_menu != NULL) update_preview_win(preview_win);
}

void destroy_ui(){
	destroy_cwd_win(cwd_win);
	destroy_parent_win(parent_win);
	destroy_current_win(current_win);
	if (preview_menu != NULL) destroy_preview_win(preview_win);
}

void check_for_resize(int ch){
	if (ch == KEY_RESIZE){
		clear();
		getmaxyx(stdscr, total_rows, total_cols);
		refresh();
		destroy_ui();
		destroy_menus();
		init_ui();
		init_menus();
		update_ui();
	}
}


int main(){
	// Parse for cmd line args
	
	// Intialize ncurses
	initscr();
	cbreak();
	keypad(stdscr, TRUE);
	noecho();
	curs_set(0); //makes cursor invisible
	refresh();

	//intialize 
	getmaxyx(stdscr, total_rows, total_cols);
	init_ui();
	update_ui();
	
	init_menus();
	wdraw_menu(current_win, curr_menu, 1, 1);
	wdraw_menu(parent_win, parent_menu, 1, 1);
	//wdraw_menu(preview_win, preview_menu, 1, 1);

	//event loop
	int ch;
	while((ch = getch()) != 'q'){
		check_for_resize(ch);	
		update(ch);
		refresh();
	}

	destroy_ui();	
	destroy_menus();
	endwin();	
	return 0;	
}
