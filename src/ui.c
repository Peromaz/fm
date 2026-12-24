#include "ui.h"
#include "menu.h"

//========== CWD ==========//
WINDOW *init_cwd_win(){
	WINDOW *cwd_win = newwin(1,0,0,0);
	return cwd_win;
}
extern WINDOW *cwd_win;
void update_cwd_win(){
	extern Menu *curr_menu;
	char cwd_buff[PATH_MAX];
	getcwd(cwd_buff, sizeof(cwd_buff));
	wclear(cwd_win);
	if (curr_menu != NULL){
		mvwprintw(cwd_win, 0, 0, "%s/%s",
				cwd_buff, curr_menu->options[curr_menu->current_choice_index].filename);
	}
	else{
		mvwprintw(cwd_win, 0, 0, "%s", cwd_buff);
	}
	wrefresh(cwd_win);
}

void destroy_cwd_win(WINDOW *cwd_win){
	update_cwd_win();
	delwin(cwd_win);
}

//========== Parent Window ==========//
WINDOW *init_parent_win(int rows, int cols){
	WINDOW *parent_win = newwin(rows - 1, cols / 6, 1, 0);
	return parent_win;
}

void update_parent_win(WINDOW *parent_win){
	int max_row, max_col;
	getmaxyx(parent_win, max_row, max_col);

	wattron(parent_win, A_UNDERLINE);
	mvwprintw(parent_win, 0, 0, "PARENT");	
	int len = 6;
	for (int i = 0; i < max_col - len; i++){
		mvwprintw(parent_win, 0, len + i, " ");
	}
	wattroff(parent_win, A_UNDERLINE);

	mvwvline(parent_win, 0, max_col - 1, ACS_VLINE, max_row);
	//box(parent_win, 0, 0);
	wrefresh(parent_win);
}

void destroy_parent_win(WINDOW *parent_win){
	update_parent_win(parent_win);
	delwin(parent_win);
}

//========== Current Window ==========//
WINDOW *init_current_win(int rows, int cols){
	WINDOW *current_win = newwin(rows -1 , cols / 3, 1, cols / 6);
	return current_win;
}

void update_current_win(WINDOW *current_win){
	int max_row, max_col;
	getmaxyx(current_win, max_row, max_col);

	wattron(current_win, A_UNDERLINE);
	mvwprintw(current_win, 0, 0, "CURRENT");	
	int len = 7;
	for (int i = 0; i < max_col - len; i++){
		mvwprintw(current_win, 0, len + i, " ");
	}
	wattroff(current_win, A_UNDERLINE);

	mvwvline(current_win, 0, max_col - 1, ACS_VLINE, max_row);
	//box(current_win, 0, 0);
	wrefresh(current_win);
}

void destroy_current_win(WINDOW *current_win){
	update_current_win(current_win);
	delwin(current_win);
}

//========== preview Window ==========//
WINDOW *init_preview_win(int rows, int cols){
	WINDOW *preview_win = newwin(rows - 1, 0, 1, (cols / 6) + (cols / 3) );
	return preview_win;
}

void update_preview_win(WINDOW *preview_win){
	int max_col = getmaxx(preview_win);

	wattron(preview_win, A_UNDERLINE);
	mvwprintw(preview_win, 0, 0, "PREVIEW");	
	int len = 7;
	for (int i = 0; i < max_col - len; i++){
		mvwprintw(preview_win, 0, len + i, " ");
	}
	wattroff(preview_win, A_UNDERLINE);
	//mvwvline(preview_win, 0, max_col - 1, ACS_VLINE, max_row);
	//box(preview_win, 0, 0);
	wrefresh(preview_win);
}

void destroy_preview_win(WINDOW *preview_win){
	update_preview_win(preview_win);
	delwin(preview_win);
}

