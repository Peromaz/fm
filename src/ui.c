#include "ui.h"

//========== CWD ==========//
WINDOW *init_cwd_win(){
	WINDOW *cwd_win = newwin(1,0,0,0);
	return cwd_win;
}

void update_cwd_win(WINDOW *cwd_win){
	//Get coordinates of cwd window
	int y, x;
	getbegyx(cwd_win, y, x);
	move(y, x);
		
	char cwd_buff[PATH_MAX];
	getcwd(cwd_buff, sizeof(cwd_buff));
	wclrtoeol(cwd_win);
	wprintw(cwd_win, "%s", cwd_buff);
	wrefresh(cwd_win);
}
void rp_home_cwd_win(char cwd_buff[PATH_MAX]){
	return;
}

void destroy_cwd_win(WINDOW *cwd_win){
	update_cwd_win(cwd_win);
	delwin(cwd_win);
}

//========== Parent Window ==========//

void draw_panel(WINDOW *win, int width, const char *panel_description ){
	mvwprintw(win, 1, 1, "%s", panel_description);
	/* Adds line flush with rest of window */
	mvwaddch(win, 2, 0, ACS_LTEE);
	mvwhline(win, 2, 1, 0, width - 2);
	mvwaddch(win, 2, width-1, ACS_RTEE); 
	// draw
	wrefresh(win);
}


WINDOW *create_new_window(int height, int width, int starty, int startx){
	WINDOW *local_window;
	local_window = newwin(height, width, starty, startx);
	box(local_window, 0, 0);
	return local_window;
}

void destroy_window(WINDOW *local_window){
	wborder(local_window, ' ', ' ', ' ',' ',' ',' ',' ',' ');
	wrefresh(local_window);
	delwin(local_window);
}

void erase_ui(){
	endwin();
}

