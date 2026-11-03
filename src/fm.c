/* 
 * Written by Peromaz 
 * This is meant to be a very simple file manager for unix based operating systems, although only tested on linux so far. 
 * If you see any bugs throughout the project, improvements to make, or just general inqueries related to the project, please email me at
 * peromaz@proton.me
 */
#include "ui.h"
//#include "menu.h"
//#include "statemachine.h"


/* Intializing the Previous, Current and Next Windows and Menus */
static WINDOW *cwd_win;
static WINDOW *parent_win;
static WINDOW *current_win;
static WINDOW *preview_win;
//static WINDOW *fileinfo_win;

static size_t total_rows;
static size_t total_cols;

void check_for_resize(int ch){
	if (ch == KEY_RESIZE){
		clear();
		getmaxyx(stdscr, total_rows, total_cols);
		refresh();
		destroy_cwd_win(cwd_win);
		destroy_parent_win(parent_win);
		destroy_current_win(current_win);
		destroy_preview_win(preview_win);
		cwd_win = init_cwd_win();	
		parent_win = init_parent_win(total_rows, total_cols);
		current_win = init_current_win(total_rows, total_cols);
		preview_win = init_preview_win(total_rows, total_cols);
		update_cwd_win(cwd_win);
		update_parent_win(parent_win);	
		update_current_win(current_win);
		update_preview_win(preview_win);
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
	cwd_win = init_cwd_win();	
	parent_win = init_parent_win(total_rows, total_cols);
	current_win = init_current_win(total_rows, total_cols);
	preview_win = init_preview_win(total_rows, total_cols);
	update_cwd_win(cwd_win);
	update_parent_win(parent_win);	
	update_current_win(current_win);
	update_preview_win(preview_win);
	int c;
	while((c = getch())!= 'q'){
		check_for_resize(c);		
		refresh();
	}
	
	destroy_cwd_win(cwd_win);
	destroy_parent_win(parent_win);
	destroy_current_win(current_win);
	destroy_preview_win(preview_win);
	
	endwin();	
	return 0;	
}
