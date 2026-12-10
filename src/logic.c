#include <ncurses.h>
#include <stdlib.h>
#include <string.h>

#include "logic.h"
#include "graphics.h"
#include "gameboard.h"

/* get player coordinates from map
 * if unable to, return -1, -1 */
Coord get_player_coord(Map *map) {
	for (int y = 0; y < MAP_SIZE; ++y)
		for (int x = 0; x < MAP_SIZE; ++x)
			if (map->tiles[y][x].type == T_PLAYER)
				return (Coord){y, x};
	/* this is would basically be error territory */
	printf("Failed to get player coordinates");
	exit(0);
}

/* returns a val if you moved or not
 * NOTE consider making this agnostic to any tile,
 * could work for a monster too
 *
 * FIXME rewrite elegantly
 * Returns Coords of the moved tile???
 * Take a coord
 * start using coords everywhere, have functions take y and x in a coord so they can all return them
 * TODO change to tracked_pos? like other function
 */
Coord move_tile(Coord tile_pos, Map *map, int key) {

	switch (key) {
	case KEY_UP:
		/* FIXME tiles may not have the correct position values */
		if (map->tiles[tile_pos.y - 1][tile_pos.x].type == T_PATH) {
			/* copy player to the space, then make a new path tile */
			memcpy(&map->tiles[tile_pos.y - 1][tile_pos.x], &map->tiles[tile_pos.y][tile_pos.x], sizeof(Tile));
			Tile replacement = create_tile(tile_pos.y, tile_pos.x, T_PATH, 0, 0);
			memcpy(&map->tiles[tile_pos.y][tile_pos.x], &replacement, sizeof(Tile));
			
			--tile_pos.y;
			return tile_pos;
		}
		return tile_pos;
		
	case KEY_DOWN:
		if (map->tiles[tile_pos.y + 1][tile_pos.x].type == T_PATH) {
			/* copy player to the space, then make a new path tile */
			memcpy(&map->tiles[tile_pos.y + 1][tile_pos.x], &map->tiles[tile_pos.y][tile_pos.x], sizeof(Tile));
			Tile replacement = create_tile(tile_pos.y, tile_pos.x, T_PATH, 0, 0);
			memcpy(&map->tiles[tile_pos.y][tile_pos.x], &replacement, sizeof(Tile));

			++tile_pos.y;
			return tile_pos;
		}
		return tile_pos;
		
	case KEY_LEFT: /* HACK nothing wrong but could be WAY cleaner */
		map->tiles[tile_pos.y][tile_pos.x].unique.player.direction =
			(map->tiles[tile_pos.y][tile_pos.x].unique.player.direction + 3) % 4;
		
		tile_pos = transpose_map(tile_pos, map, 'l');
		return tile_pos;
		
	case KEY_RIGHT: /* HACK nothing wrong but could be WAY cleaner */
		/* FIXME this works only for if the tile is a player */
		map->tiles[tile_pos.y][tile_pos.x].unique.player.direction =
			(map->tiles[tile_pos.y][tile_pos.x].unique.player.direction + 1) % 4;

		tile_pos = transpose_map(tile_pos, map, 'r');
		return tile_pos;
		
	default:
		printf("Unknown key entered");
		break;
	}
	return (Coord){-1, -1};
}

/* TODO add ? to graphics with something other than a wall */
/* TODO add ? and the name of the tile printed on forewalls */
void print_environment(Coord coord, Map *map) {
	/* This is extremely hard to write in some systematic clear way
	 * that I'm not just going to have to rework later.
	 * I'm going to mark some functionality visually using
	 * P for player, [] for paths and W for walls
	 * i.e. []P would indicate there is logic checking
	 * for a path left of the player */
	
	int player_y = coord.y;
	int player_x = coord.x;
	
	/* TODO see if this can be removed */
	for (int y = 1; y < 30; ++y) /* TODO make 120 a defined screen size */
		for (int x = 0; x < 120; ++x)
			mvaddch(y, x, ' ');
	
	/* booleans */
	int wall = 0;
	int arrow_left = 1;
	int arrow_right = 1;
	
	/* W
	 * P */
	if (map->tiles[player_y - 1][player_x].type != T_PATH) {

		/* HACK */
		switch (map->tiles[player_y - 1][player_x].type) {
		case T_WALL:
			print_graphic(3, 8, "wall-face");
			break;

		case T_DOOR:
			print_graphic(3, 8, "door-face");
			break;

		case T_LEVER:
			print_graphic(3, 8, "lever-face-1");
			break;

		default:
			mvprintw(25, 25, "Failure to find graphic");
			break;
		}
		
		/*  W
		 * WP */
		if (map->tiles[player_y][player_x - 1].type != T_PATH) {
			print_graphic(1, 2, "wall-left-1");
			arrow_left = 0;
			
		/* WW
		 *  P */
		} else if (map->tiles[player_y - 1][player_x - 1].type != T_PATH) {
			print_graphic(3, 2, "wall-face-left");
		}
		
		/* W
		 * PW */
		if (map->tiles[player_y][player_x + 1].type != T_PATH) {
			print_graphic(1, 68, "wall-right-1");
			arrow_right = 0;

		/* WW
		 * P */
		} else if (map->tiles[player_y - 1][player_x + 1].type != T_PATH) {
			print_graphic(3, 68, "wall-face-right");
		}

		if (arrow_left)
			print_graphic(23, 4, "arrow-direction-left");
		if (arrow_right)
			print_graphic(23, 64, "arrow-direction-right");
		
		/* Entire logic complete for W
		 *                           P
		 */
		return;

		/* W
		 *
		 * P */
	} else if (player_y - 2 >= 0 && map->tiles[player_y - 2][player_x].type != T_PATH) {
		wall = 1;

	/* W
	 *
	 *
	 * P */
	} else if (player_y - 3 >= 0 && map->tiles[player_y - 3][player_x].type != T_PATH) {
		
		switch (map->tiles[player_y - 3][player_x].type) {
		case T_WALL:
			print_graphic(8, 25, "wall-face-fore");
			break;

		case T_DOOR:
			print_graphic(8, 25, "door-face-fore");
			break;

		case T_LEVER:
			print_graphic(8, 25, "lever-face-fore-1");
			break;

		default:
			mvprintw(25, 25, "Error printing");
			break;
		}
	}
	
	print_graphic(20, 35, "arrow-direction-up");

	/* Left side logic begins
	 */

	/* boolean */
	int wall_left_fore = 0;

	/* W
	 * #
	 *
	 *  P
	 */ 
	if (player_y - 3 >= 0
		&& map->tiles[player_y - 3][player_x - 1].type != T_PATH
		&& map->tiles[player_y - 2][player_x - 1].type == T_PATH) {
		print_graphic(8, 2, "wall-face-left-fore");

	/* W
	 * W
	 *
	 *  P */
	} else if (player_y - 3 >= 0
			   && map->tiles[player_y - 3][player_x - 1].type != T_PATH
			   && map->tiles[player_y - 2][player_x - 1].type != T_PATH) {
		print_graphic(6, 21, "wall-left-fore");
		wall_left_fore = 1;
	}
	
	/* W
	 *  P */
	if (map->tiles[player_y - 1][player_x - 1].type != T_PATH) {
		print_graphic(3, 2, "wall-left-2");

		/* W
		 * W
		 *  P */
		if (map->tiles[player_y - 2][player_x - 1].type != T_PATH) {
			print_graphic(6, 21, "wall-left-fore");
		}
	} else if (wall_left_fore) {
		print_graphic(6, 2, "wall-left-corner");
	}

	/* WP */
	if (map->tiles[player_y][player_x - 1].type != T_PATH) {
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
	if (player_y - 3 >= 0
		&& map->tiles[player_y - 3][player_x + 1].type != T_PATH
		&& map->tiles[player_y - 2][player_x + 1].type == T_PATH) {
		print_graphic(8, 50, "wall-face-right-fore");

	/*   W
	 *   W
	 *
	 *  P */
	} else if (player_y - 3 >= 0
			   && map->tiles[player_y - 3][player_x + 1].type != T_PATH
			   && map->tiles[player_y - 2][player_x + 1].type != T_PATH) {
		print_graphic(6, 50, "wall-right-fore");
		wall_right_fore = 1;
	}
	
	/*   W
	 *  P */
	if (map->tiles[player_y - 1][player_x + 1].type != T_PATH) {
		print_graphic(3, 56, "wall-right-2");

		/*   W
		 *   W
		 *  P */
		if (map->tiles[player_y - 2][player_x + 1].type != T_PATH) {
			print_graphic(6, 50, "wall-right-fore");
		}
	} else if (wall_right_fore) {
		print_graphic(6, 56, "wall-right-corner");
	}

	/* PW */
	if (map->tiles[player_y][player_x + 1].type != T_PATH) {
		print_graphic(1, 68, "wall-right-1");
	}

	/* Right side logic ends
	 */

	/* W
	 * P
	 */
	if (wall) {

		switch (map->tiles[player_y - 2][player_x].type) {
			
		case T_WALL:
			print_graphic(6, 20, "wall");
			break;

		case T_DOOR:
			print_graphic(6, 20, "door");
			break;

		case T_LEVER:
			print_graphic(6, 20, "lever-1");
			break;

		default:
			mvprintw(25, 25, "Error printing");
		}
	}

	/* #P */
	if (map->tiles[player_y][player_x - 1].type == T_PATH)
		print_graphic(23, 4, "arrow-direction-left");

	/* P# */
	if (map->tiles[player_y][player_x + 1].type == T_PATH)
		print_graphic(23, 64, "arrow-direction-right");
}

/* TODO create lever in create tiles */
/* TODO NOTE FIXME y and x will not be transcribed correctly, figure out how to manage this
 * try to transcribe the map within act_on_tile? */

void act_on_tile(int y, int x, Map *map) {

	/* Coord tile_pos = (Coord){y, x}; */
	
	/* mvprintw(DEBUG_Y++, DEBUG_X, "act_on_tile called\n"); */
	/* mvprintw(DEBUG_Y++, DEBUG_X, "y = %5d, x = %5d\n", tile_pos.y, tile_pos.x); */

	/* Transpose back to North */
	/* FIXME doesn't work here */
	/* int original_direction = map->direction; */
	/* while (map->direction != NORTH) { */
	/* 	tile_pos = transpose_map(tile_pos, map, 'l'); */
	/* 	mvprintw(DEBUG_Y++, DEBUG_X, "left turn\n"); */
	/* 	mvprintw(DEBUG_Y++, DEBUG_X, "y = %5d, x = %5d\n", tile_pos.y, tile_pos.x); */
	/* } */

	/* FIXME y and x aren't corrected here */
	/* Tile *tile = &map->tiles[tile_pos.y][tile_pos.x]; */

	Tile *tile = &map->tiles[y][x];

	switch (tile->type) {

	case T_LEVER:
		/* TODO just transcribe the aux1 and 2 */
		Coord acting = {.y = tile->unique.lever.acting_y, .x = tile->unique.lever.acting_x};
		acting = transpose_coord_north(acting, map->direction);
		act_on_tile(acting.y, acting.x, map);
		mvprintw(DEBUG_Y++, DEBUG_X, "%d %d\n", acting.y, acting.x);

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
		/* TODO add key/named key logic */
		Tile new_tile = create_tile(y, x, T_PATH, 0, 0);
		map->tiles[y][x] = new_tile;
		/* FIXME do the above with 'tile' */
		break;

	default:
		break;
	}

	/* TODO use directions to transpose in a specific direction */
	/* while (map->direction != original_direction) */
		/* transpose_map((Coord){-1,-1}, map, 'l'); */
	
	return;
}
	
