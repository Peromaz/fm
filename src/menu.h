#ifndef MENU_H
#define MENU_H

#define _POSIX_C_SOURCE 200809L

#include <ncurses.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <linux/limits.h>

#define DOTANDDOTDOT 2

typedef struct Option{
	char filename[NAME_MAX];	
	char permissions[12];
	bool hidden;
}Option;

typedef struct Menu{
	int current_choice_index;
	int option_count;
	Option *options;
}Menu;


int is_directory(const char* directory);

int get_dir_entry_count(DIR *dir_ptr);
//char *get_file_mode(const char* directory, char file_mode_buff[12]);

void free_menu(Menu *menu);

Menu *create_menu(const char* directory);

void wdraw_menu(WINDOW *win, Menu *menu, int y, int x);

char *get_next_directory();

void update(int ch);
#endif
