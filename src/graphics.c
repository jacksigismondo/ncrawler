#include <ncurses.h>
#include <string.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <dirent.h>
#endif

#include "graphics.h"

int SCREEN_Y = 50;
int SCREEN_X = 120;

int DEBUG_Y = (50 / 2) + 1;
int DEBUG_X = (120 / 2) + 1;

/* TODO remove */
/* void erase_outside_border() { */
	
/* 	for (int y = 0; y < SCREEN_Y + 1; ++y) { */
/* 		for (int x = SCREEN_X + 1; x < SCREEN_X * 2; ++x) { */
/* 			mvaddch(y, x, ' '); */
/* 		} */
/* 	} */
/* } */

/* TODO remove */
/* CAPITALIZE THE NAMES AS THEY'RE SIMILAR TO ENUMS */
/* void init_graphics() { */
/* 	INIT_GRAPHIC(RAT, "jump/rat"); */
/* } */

void dir(char *file_path) {
	#ifdef _WIN32
	printf("You are running a windows machine");
	
	#else
	printf("You are running a linux machine");
	DIR *dir = opendir(".");

	if (!dir) {
		perror("Could not open directory");
		return;
	}

	struct dirent *dir_entry;

	while ((dir_entry = readdir(dir)) != NULL) {
		printf("%s\n", dir_entry->d_name);
	}

	closedir(dir);
	
	#endif
	return;
}
	
Graphic read_graphic(char *file_name) { /* TODO make not void */
	
	char file_path[200] = "graphics/";
	snprintf(file_path + strlen(file_path), sizeof(file_path) - strlen(file_path), "%s", file_name);
	snprintf(file_path + strlen(file_path), sizeof(file_path) - strlen(file_path), "%s", ".txt");

	FILE *file_ptr = fopen(file_path, "r");
	if (file_ptr == NULL)
	{
		printf("Error: Could not find file %s", file_name);
		exit(1);
	}
	// make temporary arrays and free them if unneccessary then allocate to each

	char lines[SCREEN_Y - 2][SCREEN_X - 4 + 1];
	int line_widths[SCREEN_Y - 2]; /* TODO make size_t? */

	int ch;
	int y = 0;
	int x = 0;
	int width = 0;
	int height = 0;
	while ((ch = fgetc(file_ptr)) != EOF) {
		
		if (ch == '\n') {
			/* finding max width */
			if (x > width) width = x;
			
			line_widths[y] = x + 1;
			x = 0;
			y += 1;
			continue; 				/* NOTE remove to add back newline chars */
		} else {
			lines[y][x++] = ch;	/* TODO See if this actually records the char and not an int */
		}
	}

	// because indexes start at 0
	height = y + 1;
	width += 1;
	
	/* TODO just write the contents of the actual string */

	Graphic graphic = {
		.height = height,
		.width = width,
		.contents = malloc(height * sizeof(char *))
	};

	for (int i = 0; i < height; ++i) {
		/* NOTE + 1 for the '\0' */
		graphic.contents[i] = malloc(line_widths[i] + 1);
		memcpy(graphic.contents[i], lines[i], line_widths[i] + 1);
	}
	return graphic;
}

void print_read_graphic(int y, int x, Graphic graphic) {

	for (int i = 0; i < graphic.height; ++i) {
		mvaddstr(y + i, x, graphic.contents[i]);
	}
}


void print_graphic(int y, int x, char *file_name) {
	int init_x = x;

	/* I could use strcat but I'm just getting in the habit
	 * of using this method because it's safer
	 */
	char file_path[200] = "graphics/";
	snprintf(file_path + strlen(file_path), sizeof(file_path) - strlen(file_path), "%s", file_name);
	snprintf(file_path + strlen(file_path), sizeof(file_path) - strlen(file_path), "%s", ".txt");

	FILE *file_ptr = fopen(file_path, "r");
	if (file_ptr == NULL)
	{
		printf("Error: Could not find file");
		return;
	}
	// Read the file char by char.
	int ch; // NOTE This is an int to handle EOF.
	while ((ch = fgetc(file_ptr)) != EOF)
	{
		if (ch == '\n')
		{
			x = init_x;
			y += 1;
		} else if (x < SCREEN_X) { // don't print out of bounds
			mvaddch(y, x++, ch);
		}
	}
	fclose(file_ptr);
}

/* TODO */
void print_graphic_static(char *graphic) {
	return;
}

void
get_graphic_sizes(int *height, int *width, char *file_name)
{
	// Sandwich file_name with the folder and .txt
	char file_path[200] = "graphics/";
	strcat(file_path, file_name);
	strcat(file_path, ".txt");
	
	FILE *fp = fopen(file_path, "r");
	if (fp == NULL)
		return;

	int ch;
	*height = 0; // NOTE
	*width = 0;
	int max_width = 0;

	while ((ch = fgetc(fp)) != EOF)
	{
		if (ch == '\n')
		{
			*height += 1;
			if (*width > max_width)
				max_width = *width;
			*width = 0;
		}
		else
			*width += 1;
	}
	*width = max_width;
}

void print_border_dungeon() {
	for (int x = 0; x < 120; ++x) {
		// Top bar
		mvaddch(0, x, '|');
		// Middle bar
		mvaddch(29, x, '|');
		// Bottom bar
		mvaddch(50, x, '|');

		// Advance the cursor.
		x += 1;

		// Top bar
		mvaddch(0, x, '-');
		// Middle bar
		mvaddch(29, x, '-');
		// Bottom bar
		mvaddch(50, x, '-');
	}
	for (int y = 1; y < 51; ++y) {
		// Left bar
		mvaddch(y, 0, '-');
		mvaddch(y, 1, '|');
		// Middle bar
		mvaddch(y, 75, '|');
		mvaddch(y, 76, '-');
		// Right bar
		mvaddch(y, 119, '|');
		mvaddch(y, 120, '-');

		// Advance the cursor.
		y += 1;

		// Left bar
		mvaddch(y, 0, '|');
		mvaddch(y, 1, '-');
		// Middle bar
		mvaddch(y, 75, '-');
		mvaddch(y, 76, '|');
		// Right bar
		mvaddch(y, 119, '-');
		mvaddch(y, 120, '|');
	}
	// -.-
	mvaddch(0, 120, '|');
	mvprintw(28, 50, "This is 28");
}

void
print_border()
{
	for (int x = 0; x < 120; ++x)
	{
		// Top bar
		mvaddch(0, x, '|');
		// Bottom bar
		mvaddch(50, x, '|');

		// Advance the cursor
		x += 1;

		// Top bar
		mvaddch(0, x, '-');
		// Bottom bar
		mvaddch(50, x, '-');
	}
	for (int y = 1; y < 51; ++y)
	{
		// Left bar
		mvaddch(y, 0, '-');
		mvaddch(y, 1, '|');
		// Right bar
		mvaddch(y, 119, '|');
		mvaddch(y, 120, '-');
	
		// Advance the cursor.
		y += 1;
	
		// Left bar
		mvaddch(y, 0, '|');
		mvaddch(y, 1, '-');
		// Right bar
		mvaddch(y, 119, '-');
		mvaddch(y, 120, '|');
	}
	// -.-
	mvaddch(0, 120, '|');
}
