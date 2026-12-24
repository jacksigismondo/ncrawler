#ifndef GRAPHICS_H
#define GRAPHICS_H

extern int SCREEN_Y;
extern int SCREEN_X;

extern int DEBUG_Y;
extern int DEBUG_X;
/* NOTE variable argument macro */
#define DEBUG(...) mvprintw(DEBUG_Y++, DEBUG_X, __VA_ARGS__)

#define INIT_GRAPHIC(name, file_path) \
	Graphic G_##name = read_graphic(file_path);

/* HACK rewrite to automatically load from a starting folder */
#define INIT_GRAPHICS() \
	INIT_GRAPHIC(RAT, "jump/rat"); \


	
typedef struct Graphic {
	int height;
	int width;
	/* 2D string array */
	char **contents;
} Graphic;


// take a (y,x) pair and print the filename found in graphics/
// NEEDS TO USE MVADDCH!
// Why?: It enables printing outside of the current frame.
/* FIXME see if I can print entire graphics faster */
void print_graphic(int y, int x, char *filename);
/* feed ideally a 2x2 array of ints and a graphic
 * and populate their values */
void get_graphic_sizes(int *height, int *width, char *file_name);

void dir(char *file_path);
	

// outlay the regular dungeon pov boundaries.
void print_border_dungeon();

// outlay the most basic game container.
void
print_border();

Graphic read_graphic();
void print_read_graphic(int y, int x, Graphic graphic);		/* TODO turn this into print_graphic */

void erase_outside_border();

#endif // GRAPHICS_H
