#include <ncurses.h>
#include <string.h>
#include <stdlib.h>

/* windows/unix */
#ifdef _WIN32
#include <windows.h>
#else
#include <dirent.h>
#endif

#include "graphics.h"

/* TODO queue graphics to load then print them */

int SCREEN_Y = 50;
int SCREEN_X = 120;

int DEBUG_Y = (50 / 2) + 1;
int DEBUG_X = (120 / 2) + 1;

Graphic **GRAPHICS = NULL;
size_t GRAPHICS_SIZE = 0;

void flush_graphics() {
	/* HACK */
	/* TODO actually flush graphics and free memory */
	GRAPHICS_SIZE = 0;
}


/* NOTE IF A .TXT FILE STARTS WITH BLANK LINES IT WILL ERROR! I DON'T KNOW WHY! */
void load_graphics(char* directory) {

	/* TODO add windows support */
	#ifdef _WIN32
	
	#else
	
	char directory_path[256];
	snprintf(directory_path, sizeof(directory_path), "graphics/%s/", directory);
	DIR *dir = opendir(directory_path);
	if (!dir) {
		perror("Could not open directory");
	}
	
	struct dirent *entry;
	int file_count = 0;
	int filler_count = 0;		/* . & .. */
	Graphic *current_graphic;

	while ((entry = readdir(dir)) != NULL) {
		/* ignoring . & .. */
		if (filler_count < 2) {
			++filler_count;
		} else {
			++file_count;
			
			/* increase graphics allotment by 1 */
			GRAPHICS = realloc(GRAPHICS, (file_count + GRAPHICS_SIZE) * sizeof(Graphic *));
			GRAPHICS[file_count + GRAPHICS_SIZE - 1] = malloc(sizeof(Graphic));

			char file_path[256];
			snprintf(file_path, sizeof(file_path), "graphics/%s/%s", directory, entry->d_name);
			*GRAPHICS[file_count + GRAPHICS_SIZE - 1] = read_graphic(file_path);

			/* remove ext by replacing . with '\0' in entry->d_name */
			char *extension = strrchr(entry->d_name, '.');
			if (extension != NULL) {
				*extension = '\0';
			}

			/* name the graphic for reference in functions */
			GRAPHICS[file_count + GRAPHICS_SIZE - 1]->name = malloc(strlen(entry->d_name) + 1); /* NOTE added +1 */
			strcpy(GRAPHICS[file_count + GRAPHICS_SIZE - 1]->name, entry->d_name);
		}
	}
	/* NOTE null terminated for use in loops */
	GRAPHICS = realloc(GRAPHICS, (file_count + GRAPHICS_SIZE + 1) * sizeof(Graphic *));
	GRAPHICS[file_count + GRAPHICS_SIZE] = NULL;
	/* NOTE TODO check + gsize if not remove */
	closedir(dir);

	/* append total number of graphics */
	GRAPHICS_SIZE += file_count;
	
	#endif
}

void pg(Graphic **g) {
	printf("reached!\n");

	for (int i = 0; i < GRAPHICS_SIZE; ++i) {
		printf("%s\n", g[i]->name);
	}
}

Graphic read_graphic(char *file_path) { /* TODO make not void */

	FILE *file_ptr = fopen(file_path, "r");
	
	if (file_ptr == NULL) {
		printf("Error: Could not find file %s", file_path);
		exit(1);
	}
	// reading into a temp array
	/* char lines[SCREEN_Y - 2][SCREEN_X - 4 + 1]; HACK expand to print the border */
	char lines[SCREEN_Y + 2][SCREEN_X + 4 + 1];
	
	int y = 0;
	int x = 0;
	int x_max = 0;
	int ch;
	while ((ch = fgetc(file_ptr)) != EOF) {
		
		if (ch == '\n') {
			/* finding max x_max */
			if (x > x_max) x_max = x;
			/* replace '\n' with '\0' */
			lines[y][x++] = '\0';
			x = 0;
			++y;
			
		} else {
			lines[y][x++] = ch;
		}
	}
	/* because indexes start at 0 */
	/* TODO x_max -= 1; see if this actually needs to be incremented */
	/* NOTE no longer ++y, extra newline will overdo it */
	
	Graphic graphic = {
		.height = y,
		.width = x_max,
		.contents = malloc(y * sizeof(char *))
	};
	for (int i = 0; i < y; ++i) {
		/* +1 for the '\0' */
		/* replaced '\n' with '\0' so strlen uses the same space */
		graphic.contents[i] = malloc(strlen(lines[i]) + 1);
		/* TODO change to snprintf because it's safer? */
		strcpy(graphic.contents[i], lines[i]);
	}
	return graphic;
}

void print_graphic(int y, int x, char* name) {

	Graphic *graphic = NULL;
	/* find */
	for (int i = 0; i < GRAPHICS_SIZE; ++i) {
		if (!strcmp(GRAPHICS[i]->name, name)) {
			graphic = GRAPHICS[i];
		}
	}
	if (graphic == NULL) {
		printf("ERROR: graphic %s not found!", name);
		exit(1);
	} else if (!strcmp(graphic->name, "border-base") || !strcmp(graphic->name, "border-dungeon")) {
		/* special edge case for borders */
		for (int i = 0; i < graphic->height; ++i) {
			mvaddstr(i, 0, graphic->contents[i]) ;
		}
		return;
	}

	/* out of bounds -x logic */
	int x_diff_1 = 0;
	if (x < 0) {
		x_diff_1= -1 * x;
		x = 0;		
	}

	int x_diff_2 = 0;
	if ((graphic->width + x) > SCREEN_X) {
		x_diff_2 = -1 * (SCREEN_X - (graphic->width + x));
	}
	
	/* out of bounds -y logic TODO */
	int y_diff_1 = 0;
	if (y < 0) {
		y_diff_1 = -1 * y;
	}

	/* out of bounds +y logic */
	int y_diff_2 = 0;	
	if (y + graphic->height > SCREEN_Y) {
		y_diff_2 = (y+graphic->height) - SCREEN_Y;
	}

	/* print */
	for (int i = y_diff_1; i < graphic->height - y_diff_2; ++i) {
		if (x + graphic->width > SCREEN_X) {
			/* NOTE .* prints number of characters [*] */
			mvprintw(y + i, x, "%.*s", (int)strlen(graphic->contents[i]) - x_diff_2, graphic->contents[i]);
		} else {
			mvaddstr(y + i, x, graphic->contents[i] + x_diff_1);
		}
	}
}

/* HACK consider getting rid of these functions */
void print_border() {
	/* TODO check to see if graphics are loaded */
	print_graphic(0, 0, "border-base");
}	

/* HACK consider getting rid of these functions */
void print_border_dungeon() {
	/* TODO check to see if graphics are loaded */
	print_graphic(0, 0, "border-dungeon");
}
