#include "menu.h"
#include "ui.h"
#include "commands.h"

extern WINDOW *cwd_win;
extern WINDOW *parent_win;
extern WINDOW *current_win;
extern WINDOW *preview_win;
extern Menu *parent_menu;
extern Menu *curr_menu;
extern Menu *preview_menu;

int is_directory(const char* directory){
	struct stat path_stat;
	if (lstat(directory, &path_stat) != 0){
		//perror("Failed to open directory in is_directory()");
		return 0;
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

//concat directory with file
//fd = file directory
//f = file
//User must free
char *concat_fds(char *fd, char *f){
	size_t fd_s, f_s, total_size;
	fd_s = strlen(fd);
	f_s = strlen(f);
	total_size = fd_s + f_s + 1;

	char *ret = (char*) malloc(total_size);	
	if (ret == NULL){
		return NULL;
	}
	
	memcpy(ret, fd, fd_s);
	memcpy(ret + fd_s, f, f_s);
	ret[total_size - 1] = '\0';
	return ret;
}

char *get_next_directory(){
	char *filename = curr_menu->options[curr_menu->current_choice_index].filename;
	char *path = concat_fds("./",filename);
	return path;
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
		if (dir == NULL){
			menu->current_choice_index = DS_INVALID_PERMS;
			menu->option_count = DS_INVALID_PERMS;
			menu->options = NULL;
			return menu;
		}

		int count = get_dir_entry_count(dir);
		menu->current_choice_index = 0;
		menu->option_count = count - DOTANDDOTDOT;
		menu->options = (Option*) calloc(count, sizeof(Option));

		struct dirent *entry; // An entry in the data's dir_name
		//filter out . and .. 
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
	else{
		menu->current_choice_index = DS_NOT_DIR;
		menu->option_count = DS_NOT_DIR;
		menu->options = NULL;
	}
	return menu;
}

//between two points, clear that area
// [y, x)
static void werase_area(WINDOW *win, int y1, int x1, int y2, int x2){
	int maxy, maxx;
	getmaxyx(win, maxy, maxx);
	if (y1 < 0) y1 = 0;
	if (x1 < 0) x1 = 0;
	if (y2 > maxy) y2 = maxy;
	if (x2 > maxx) x2 = maxx;

	for (int y = y1; y < y2; ++y){
		for(int x = x1; x < x2; ++x){
			mvwaddch(win, y, x, ' ');
		}
	}
	wmove(win, y1, x1);
}

static void wclrtoeol_minus1(WINDOW *win, int y, int x){
	int cols = getmaxx(win);
	int col = 0;
	while (col < (cols - 1)){
		mvwaddch(win, y, col, ' ');
		col++;
	}
	wmove(win, y, x-1);
}

void toggle_hidden(){
	if (parent_menu->options != NULL){
		for (int i = 0; i < parent_menu->option_count; ++i){
			if (parent_menu->options[i].filename[0] == '.')
				parent_menu->options[i].hidden = !parent_menu->options[i].hidden;
		}
	}
	if (curr_menu->options != NULL){
		for (int i = 0; i < curr_menu->option_count; ++i){
			if (curr_menu->options[i].filename[0] == '.')
				curr_menu->options[i].hidden = !curr_menu->options[i].hidden;
		}
	}
	if (preview_menu->options != NULL){
		for (int i = 0; i < preview_menu->option_count; ++i){
			if (preview_menu->options[i].filename[0] == '.')
				preview_menu->options[i].hidden = !preview_menu->options[i].hidden;
		}
	}
}

void wdraw_menu(WINDOW *win, Menu *menu, int y, int x){
	if (menu->options == NULL){
		int h, w;
		getmaxyx(win, h, w);
		switch (menu->option_count){
			case DS_NOT_DIR:
				werase_area(win, 1, 0, h - 1, w - 1);
				mvwprintw(win, 1, 0, "Not a directory");
				break;
			case DS_INVALID_PERMS:
				werase_area(win, 1, 0, h - 1, w - 1);
				mvwprintw(win, 1, 0, "Invalid Permissions");
				break;
		}	
		wrefresh(win);
		return;
	}

	int rows, cols;	
	getmaxyx(win, rows, cols);
	//the named area
	rows--;
	if (rows <= 0) return;	
	//lowkey sum bs right here	
	int page_index = (menu->current_choice_index / rows);
	int width = cols - x - 1;
	werase_area(win, 1, 0, rows - 1, width);
	for (int row = 0; row < rows; row++){
		int index = row + (rows * page_index); 
		wclrtoeol_minus1(win, y + row, x);
		
		if (index >= menu->option_count) continue;
		if(menu->options[index].hidden) continue;

		wmove(win, y + row , x - 1);
		if ((menu == curr_menu) && index == menu->current_choice_index) wattron(win, A_REVERSE);
		wprintw(win, "%.*s", width, menu->options[index].filename);
		wattroff(win, A_REVERSE);
	}
	wrefresh(win);
}

static inline void increment_menu(){
	curr_menu->current_choice_index++;
	int cci = curr_menu->current_choice_index;
	if (cci > (curr_menu->option_count - 1)) curr_menu->current_choice_index = 0;
}

static inline void decrement_menu(){
	curr_menu->current_choice_index--;
	int cci = curr_menu->current_choice_index;
	if (cci < 0) curr_menu->current_choice_index = curr_menu->option_count - 1;
}

static inline void _update(){
	if (curr_menu->options != NULL){
		char *filename = curr_menu->options[curr_menu->current_choice_index].filename;
		char *path = concat_fds("./",filename);

		free_menu(preview_menu);
		if (path != NULL) preview_menu = create_menu(path);
		free(path);
	}
	wdraw_menu(preview_win, preview_menu, 1, 1);	
	wdraw_menu(current_win, curr_menu, 1, 1);
	update_cwd_win();
} 

void update(int ch){
	switch (ch){
		case DOWN_OPTION_KEY: 
			increment_menu();
			_update();
			break;
		case UP_OPTION_KEY: 
			decrement_menu();
			_update();
			break;
		case DESCEND_DIR_KEY:
			break;	
		case ASCEND_DIR_KEY:
			break;
//		case TOGGLE_HIDDEN_KEY:
//			//redraw all three menus
//			toggle_hidden();
//			break;
		default:
			break;
	}
}
