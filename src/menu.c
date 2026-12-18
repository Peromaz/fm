#include "menu.h"
#include "commands.h"

int is_directory(const char* directory){
	struct stat path_stat;
	if (stat(directory, &path_stat) != 0){
		perror("Failed to open directory in is_directory()");
	}
	return S_ISDIR(path_stat.st_mode);
}

int get_dir_entry_count(DIR *dir_ptr){
	int count = 0;
	struct dirent *dummy;
	while((dummy = readdir(dir_ptr))){
		++count;	
	}
	rewinddir(dir_ptr);
	return count;
}

void free_menu(Menu *menu){
	free(menu->options);
	free(menu);
}

static int cmp_options(const void* a, const void* b){
	const Option *first = a;
	const Option *second = b;
	return strcmp(first->filename, second->filename);
}

static void sort_menu(Menu *menu){
	qsort(menu->options, menu->option_count, sizeof(Option), cmp_options);
}

Menu *create_menu(const char* dir_name){
	Menu *menu = (Menu*) malloc (sizeof(Menu));
	if (!menu) perror("Menu memory allocation failed :(");
	
	if (is_directory(dir_name)){
		DIR *dir = opendir(dir_name); // Opens a dir_name stream
		if (dir == NULL) perror("Couldn't open dir_name");

		int count = get_dir_entry_count(dir);
		menu->current_choice_index = 0;
		menu->option_count = count - DOTANDDOTDOT;
		menu->options = (Option*) calloc(count, sizeof(Option));

		struct dirent *entry; // An entry in the data's dir_name
		int i = 0;
		while ((entry = readdir(dir))){
			char *entry_name = entry->d_name;
			if (strcmp(entry_name, ".") == 0 || strcmp(entry_name, "..") == 0){
				continue;
			}
			strcpy(menu->options[i].filename, entry->d_name);
			i++;
		}
		sort_menu(menu);	
		closedir(dir);
	}
	return menu;
}

static void wclrtoeol_minus1(WINDOW *win, int y, int x){
	int cols = getmaxx(win);
	int col = x;
	while (col < (cols - 1)){
		mvwaddch(win, y, col, ' ');
		col++;
	}
	wmove(win, y, x);
}

void wdraw_menu(WINDOW *win, Menu *menu, int y, int x){
	int rows, cols;	
	getmaxyx(win, rows, cols);
	
	rows--;
	
	int page_index = (menu->current_choice_index / rows);

	for (int row = 0; row < rows; row++){
		//if (menu->options[row + (rows * page_index)].hidden == true) {offset++; continue;}
		if ((row + (rows * page_index)) == menu->current_choice_index){
			wattron(win, A_REVERSE);
			wmove(win, y + row, x);
			wclrtoeol_minus1(win, y + row, x);
			wprintw(win, "%s", menu->options[row + (rows * page_index)].filename);
			wattroff(win, A_REVERSE);
		}
		else{

			wmove(win, y + row, x);
			wclrtoeol_minus1(win, y + row, x);
			wprintw(win, "%s", menu->options[row + (rows * page_index)].filename);
		}
	}
	wrefresh(win);
}

void update(WINDOW *parentwin, WINDOW *currwin, WINDOW *previewwin, Menu *menu, int ch){
	switch (ch){
		case DOWN_OPTION_KEY: 
			menu->current_choice_index++;
			if (menu->current_choice_index > (menu->option_count - 1)) menu->current_choice_index = 0;
			wdraw_menu(currwin, menu, 1, 1);
			break;
		case UP_OPTION_KEY: 
			menu->current_choice_index--;
			if (menu->current_choice_index < 0) menu->current_choice_index = menu->option_count - 1;
			wdraw_menu(currwin, menu, 1, 1);
			break;
		case DESCEND_DIR_KEY:
			break;	
		case ASCEND_DIR_KEY:
			break;
		default:
			break;
	}
}
