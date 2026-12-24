#include <ncurses.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "logic.h"
#include "graphics.h"
#include "gameboard.h"

/* get player coordinates from map
 * if unable to, return -1, -1
 */
Coord get_player_coord(Map *map) {
	for (int y = 0; y < MAP_SIZE; ++y)
		for (int x = 0; x < MAP_SIZE; ++x)
			if (map->tiles[y][x].type == T_PLAYER)
				return (Coord){y, x};
	/* this is would basically be error territory */
	printf("Failed to get player coordinates");
	exit(0);
}

int move_tile(int y, int x, Map *map, int direction) {
	
	Tile *original = get_tile(y, x, map);
	Tile *comparison;

	switch (direction) {

	case NORTH:
		comparison = get_tile(y - 1, x, map);

		if (comparison->type == T_PATH) {

			memcpy(comparison, original, sizeof(Tile));
			Tile replacement = create_tile(y, x, T_PATH, 0, 0);
			memcpy(original, &replacement, sizeof(Tile));
			return 1;
		}
		return 0;

	case SOUTH:
		comparison = get_tile(y + 1, x, map);
		
		if (comparison->type == T_PATH) {
			
			memcpy(comparison, original, sizeof(Tile));
			Tile replacement = create_tile(y, x, T_PATH, 0, 0); /* NOTE might not be right */
			memcpy(original, &replacement, sizeof(Tile));
			return 1;
		}
		return 0;

	case EAST:
		transpose_map(map, WEST);
		return 1;		

	case WEST:
		transpose_map(map, EAST);
		return 1;

	}
	return 0;
}

/* TODO add ? to graphics with something other than a wall */
/* TODO add ? and the name of the tile printed on forewalls */
void print_environment(int y, int x, Map *map) {
	/* This is extremely hard to write in some systematic clear way
	 * that I'm not just going to have to rework later.
	 * I'm going to mark some functionality visually using
	 * P for player, [] for paths and W for walls
	 * i.e. []P would indicate there is logic checking
	 * for a path left of the player
	 */
	
	/* booleans */
	int wall = 0;
	int arrow_left = 1;
	int arrow_right = 1;

	/* TODO NOTE just transcribe player_y and x */
	/* I can't do that it wont work */

	/* W
	 * P */
	if (get_tile(y - 1, x, map)->type != T_PATH) {

		/* HACK */
		switch (get_tile(y - 1, x, map)->type) {
		case T_WALL:
			print_graphic(3, 8, "wall-face");
			break;

		case T_DOOR:
			print_graphic(3, 8, "door-face");
			break;

		case T_LEVER:
			if (get_tile(y - 1, x, map)->unique.lever.switched) {
				print_graphic(7, 26, "lever-face-2");
			} else print_graphic(7, 20, "lever-face-1");
			break;

		default:
			mvprintw(25, 25, "Failure to find graphic");
			break;
		}
		
		/*  W
		 * WP */
		if (get_tile(y, x - 1, map)->type != T_PATH) {
			print_graphic(1, 2, "wall-left-1");
			arrow_left = 0;
			
		/* WW
		 *  P */
		} else if (get_tile(y - 1, x - 1, map)->type != T_PATH) {
			print_graphic(3, 2, "wall-face-left");
		}
		
		/* W
		 * PW */
		if (get_tile(y, x + 1, map)->type != T_PATH) {
			print_graphic(1, 68, "wall-right-1");
			arrow_right = 0;

		/* WW
		 * P */
		} else if (get_tile(y - 1, x + 1, map)->type != T_PATH) {
			print_graphic(3, 68, "wall-face-right");
		}

		if (arrow_left)
			print_graphic(24, 4, "arrow-direction-left");
		if (arrow_right)
			print_graphic(24, 64, "arrow-direction-right");
		
		/* Entire logic complete for W
		 *                           P
		 */
		return;

		/* W
		 *
		 * P */
	} else if (y - 2 >= 0 && get_tile(y - 2, x, map)->type != T_PATH) {
		wall = 1;

	/* W
	 *
	 *
	 * P */
	} else if (y - 3 >= 0 && get_tile(y - 3, x, map)->type != T_PATH) {
		
		switch (get_tile(y - 3, x, map)->type) {
		case T_WALL:
			print_graphic(8, 25, "wall-face-fore");
			break;

		case T_DOOR:
			print_graphic(8, 25, "door-face-fore");
			break;

		case T_LEVER:
			if (get_tile(y - 3, x, map)->unique.lever.switched) {
				print_graphic(10, 33, "lever-face-fore-2");
			} else print_graphic(10, 33, "lever-face-fore-1");
			break;

		default:
			mvprintw(25, 25, "Error printing");
			break;
		}
	}
	
	print_graphic(19, 35, "arrow-direction-up");

	/* Left side logic begins
	 */

	/* boolean */
	int wall_left_fore = 0;

	/* W
	 * #
	 *
	 *  P
	 */ 
	if (y - 3 >= 0
		&& get_tile(y - 3, x - 1, map)->type != T_PATH
		&& get_tile(y - 2, x - 1, map)->type == T_PATH) {
		print_graphic(8, 2, "wall-face-left-fore");

	/* W
	 * W
	 *
	 *  P */
	} else if (y - 3 >= 0
			   && get_tile(y - 3, x - 1, map)->type != T_PATH
			   && get_tile(y - 2, x - 1, map)->type != T_PATH) {
		print_graphic(6, 21, "wall-left-fore");
		wall_left_fore = 1;
	}
	
	/* W
	 *  P */
	if (get_tile(y - 1, x - 1, map)->type != T_PATH) {
		print_graphic(3, 2, "wall-left-2");

		/* W
		 * W
		 *  P */
		if (get_tile(y - 2, x - 1, map)->type != T_PATH) {
			print_graphic(6, 21, "wall-left-fore");
		}
	} else if (wall_left_fore) {
		print_graphic(6, 2, "wall-left-corner");
	}

	/* WP */
	if (get_tile(y, x - 1, map)->type != T_PATH) {
		print_graphic(1, 2, "wall-left-1");
	}
		
	/* Left side logic ends
	 */

	/* Right side logic begins
	 */

	/* boolean */
	int wall_right_fore = 0;

	/*   W
	 *   #
	 *
	 *  P
	 */ 
	if (y - 3 >= 0
		&& get_tile(y - 3, x + 1, map)->type != T_PATH
		&& get_tile(y - 2, x + 1, map)->type == T_PATH) {
		print_graphic(8, 50, "wall-face-right-fore");

	/*   W
	 *   W
	 *
	 *  P */
	} else if (y - 3 >= 0
			   && get_tile(y - 3, x + 1, map)->type != T_PATH
			   && get_tile(y - 2, x + 1, map)->type != T_PATH) {
		print_graphic(6, 50, "wall-right-fore");
		wall_right_fore = 1;
	}
 
	/*   W
	 *  P */
	if (get_tile(y - 1, x + 1, map)->type != T_PATH) {
		print_graphic(3, 56, "wall-right-2");

		/*   W
		 *   W
		 *  P */
		if (get_tile(y - 2, x + 1, map)->type != T_PATH) {
			print_graphic(6, 50, "wall-right-fore");
		}
	} else if (wall_right_fore) {
		print_graphic(6, 56, "wall-right-corner");
	}

	/* PW */
	if (get_tile(y, x + 1, map)->type != T_PATH) {
		print_graphic(1, 68, "wall-right-1");
	}

	/* Right side logic ends
	 */

	/* W
	 * P
	 */
	if (wall) {

		switch (get_tile(y - 2, x, map)->type) {
			
		case T_WALL:
			print_graphic(6, 20, "wall");
			break;

		case T_DOOR:
			print_graphic(6, 20, "door");
			break;

		case T_LEVER:
			if (get_tile(y - 2, x, map)->unique.lever.switched) {
				print_graphic(10, 31, "lever-2");
			} else print_graphic(10, 31, "lever-1");
			break;

		default:
			mvprintw(25, 25, "Error printing");
		}
	}

	/* #P */
	if (get_tile(y, x - 1, map)->type == T_PATH)
		print_graphic(24, 4, "arrow-direction-left");

	/* P# */
	if (get_tile(y, x + 1, map)->type == T_PATH)
		print_graphic(24, 64, "arrow-direction-right");
}

void act_on_tile(int y, int x, Map *map) {

	Tile *tile = get_tile(y, x, map);

	switch (tile->type) {

	case T_LEVER:
		/* FIXME split that long line up */
		Coord acting_coord = {tile->unique.lever.acting_y, tile->unique.lever.acting_x};
		acting_coord = transpose_coord_north(acting_coord, map->direction);
		act_on_tile(acting_coord.y, acting_coord.x, map);

		if (tile->unique.lever.switched) {
			tile->unique.lever.switched = 0;
			tile->common.graphic = "\\-";
		} else {
			tile->unique.lever.switched = 1;
			tile->common.graphic = "/+";
		}
		break;
		
	/* open the door: ie turn it into a path */
	case T_DOOR:
		*tile = create_tile(y, x, T_PATH, 0, 0);
		break;

	default:
		break;
	}
	return;
}
