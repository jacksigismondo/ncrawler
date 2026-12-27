#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <stdlib.h>

/* NOTE variable argument macro */
#define DEBUG(...) mvprintw(DEBUG_Y++, DEBUG_X, __VA_ARGS__)
extern int DEBUG_Y;
extern int DEBUG_X;

extern int SCREEN_Y;
extern int SCREEN_X;

/* TODO Just make an array of graphics and flush it */
typedef struct Graphic {
	char *name;
	int height;
	int width;
	/* 2D string array */
	char **contents;
} Graphic;
extern Graphic **GRAPHICS;
extern size_t GRAPHICS_SIZE;

/* TODO rewrite */
void flush_graphics();

/* give a directory of txt files, then fill GRAPHICS */
void load_graphics(char *directory);

/* used in load_graphics only */
Graphic read_graphic(char *file_path);

void print_graphic(int y, int x, char *name);

// outlay the regular dungeon pov boundaries.
void print_border_dungeon(); /* TODO rewrite */

// outlay the most basic game container.
void print_border(); /* TODO rewrite */

#endif // GRAPHICS_H
