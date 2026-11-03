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
WINDOW *init_parent_win(int rows, int cols);

void update_parent_win(WINDOW *parent_win);

void destroy_parent_win(WINDOW *parent_win);

WINDOW *init_current_win(int rows, int cols);

void update_current_win(WINDOW *current_win);

void destroy_current_win(WINDOW *current_win);

WINDOW *init_preview_win(int rows, int cols);

void update_preview_win(WINDOW *preview_win);

void destroy_preview_win(WINDOW *preview_win);

void draw_panel(WINDOW*, int, const char*);
void draw_ui();
void erase_ui();

WINDOW* create_new_window(int height, int width,
	int starty, int startx);

void destroy_window(WINDOW *local_window);
#endif
