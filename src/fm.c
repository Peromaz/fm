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
//static WINDOW *parent_win;
//static WINDOW *current_win;
//static WINDOW *preview_win;
//static WINDOW *fileinfo_win;

static size_t total_rows;
static size_t total_cols;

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
	update_cwd_win(cwd_win);
	
	int c;
	while((c = getch())!= 'q'){

	}
	
	destroy_cwd_win(cwd_win);

	endwin();	
	return 0;	
}
