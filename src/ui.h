#ifndef UI_H
#define UI_H
#include <ncurses.h> 
#include <unistd.h>
#include <limits.h>
#include <string.h>
#include <linux/limits.h>
#include <dirent.h>
/*
 * Intializes the window (though it's only a line) for display of the current
 * working directory
 * @return a pointer to the current working directory window
 */
WINDOW *init_cwd_win();
/*
 * Updates the current working directory window with, you guessed, the new current
 * working directory
 */ 
void update_cwd_win(WINDOW *cwd_win);
/*
 * Destroys current working directory window
 * @param the cwd_win
 */
void destroy_cwd_win(WINDOW *cwd_win);
/*
 * 
 * @param the cwd_win
 */ 
void rp_home_cwd_win(char buff[]);

void draw_panel(WINDOW*, int, const char*);
void draw_ui();
void erase_ui();

WINDOW* create_new_window(int height, int width,
	int starty, int startx);

void destroy_window(WINDOW *local_window);
#endif
