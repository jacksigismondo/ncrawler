#include <stdio.h>
#include <string.h>
#include <ncurses.h>
#include <stdlib.h>

#include "gameboard.h"
#include "graphics.h"



/* TODO change magic numbers to constants */
void print_map(Map *map, int map_follows_player) {

	int screen_y = 2;
	int screen_x = 78;
	
	for (int y = 0; y < MAP_SIZE; ++y) {
		for(int x = 0; x < MAP_SIZE; ++x) {

			Tile *tile;
			if (!map_follows_player) {
				tile = &map->tiles[y][x];
			} else {
				tile = get_tile(y, x, map);
			}

			if (tile->common.revealed)
				mvaddstr(screen_y, screen_x, tile->common.graphic);

			screen_x += 2;
		}
		screen_x = 78;
		screen_y += 1;
	}
}

Coord transpose_coord(Coord coord) {
	return (Coord){.y = MAP_SIZE - 1 - coord.x, coord.y};
}

Coord transpose_coord_north(Coord coord, int direction) {
	
	while (direction != NORTH) {
		
		coord = transpose_coord(coord);
		direction = (direction + 1) % (WEST + 1);
	}
	return coord;
}

void reveal_map(int y, int x, Map *map, int reveal_size) {

	// find how much of the array is safe to access vertically
	int lower_bound = (reveal_size < y) ? (y - reveal_size) : 0;
	int upper_bound = ((y + reveal_size) < MAP_SIZE - 1) ? (y + reveal_size) : MAP_SIZE - 1;
	// find how much of the array is safe to access horizontally
	int leftward_bound = (reveal_size < x) ? (x - reveal_size) : 0;
	int rightward_bound = ((x + reveal_size) < MAP_SIZE - 1) ? (x + reveal_size) : MAP_SIZE - 1;

	for (int y = lower_bound; y <= upper_bound; ++y) {
		for (int x = leftward_bound; x <= rightward_bound; ++x) {
			/* NOTE tiles can be accessed without creating a specific pointer like this */
			get_tile(y, x, map)->common.revealed = 1;
		}
	}
}

Tile create_tile(int y, int x, TileType tile_type, int aux1, int aux2) {
	/* FIXME check if created tiles aren't automatically revealed if close to player */
	Tile tile;
	tile.type = tile_type;

	/* generic initialization */
	tile.common.y = y;
	tile.common.x = x;
	tile.common.revealed = 0;

	/* per type initialization */
	switch (tile.type) {
	case T_WALL:
		tile.common.graphic = "[]";
		break;
		
	case T_PATH:
		tile.common.graphic = "  ";
		break;

	case T_PLAYER:
		tile.common.graphic = "#!";
		break;

	case T_LEVER:
		tile.common.graphic = "\\-";
		tile.unique.lever.switched = 0;
		tile.unique.lever.acting_y = aux1;
		tile.unique.lever.acting_x = aux2;
		break;

	case T_DOOR:
		tile.common.graphic = "DD";
		break;

	default:
		break;
	}
	
	return tile;
}

void read_map(Map *map, char *file_name) {

	map->direction = NORTH;
	map->name = file_name;

	FOR_MAP(map->mappings[y][x] = (Coord){y, x};);

	/* for (int y = 0; y < MAP_SIZE; ++y) { */
	/* 	for (int x = 0; x < MAP_SIZE; ++x) { */
	/* 		map->mappings[y][x] = (Coord){y, x}; */
	/* 	} */
	/* } */
	
	char file_path[200] = "maps/";
	snprintf(file_path + strlen(file_path), sizeof(file_path) - strlen(file_path), "%s", file_name);
	snprintf(file_path + strlen(file_path), sizeof(file_path) - strlen(file_path), "%s", ".txt");
	
	FILE *file_ptr = fopen(file_path, "r");
	if (file_ptr == NULL) {
		printf("Error: Could not find file");
		return;
	}

	int y = 0;
	int x = 0;
	int ch, ch1, ch2, ch3, ch4;
	for (int i = 0; (ch = fgetc(file_ptr)) != EOF; ++i) {

		/* NOTE ch - 48 simply turns char '0' into int value 0 */
		switch(i) {
		case 0:
			ch1 = ch - 48;
			break;
			
		case 1:
			ch2 = ch - 48;
			break;
			
		case 2:
			ch3 = ch - 48;
			break;
			
		case 3:
			ch4 = ch - 48;
			int tile_type = (ch1 * 10) + ch2;
			map->tiles[y][x] = create_tile(y, x, tile_type, ch3, ch4);
			break;
			
		case 4:
			if (ch == '\n') {
				y += 1;
				x = 0;
				i = -1;
			} else if (ch == 32) { // HACK 32 = ' '
				x += 1;
				i = -1;
			}
			break;
		}
	}
	fclose(file_ptr);
}

/* TODO rename as transpose_mappings */
void transpose_map(Map *map, int direction) {	

	int turns = direction;
	map->direction = (map->direction + direction) % (WEST + 1);

	Coord mappings_copy[MAP_SIZE][MAP_SIZE];
	while (turns) {
		memcpy(mappings_copy, map->mappings, MAP_SIZE * MAP_SIZE * sizeof(Coord));

		for (int y = 0; y < MAP_SIZE; ++y) {
			for (int x = 0; x < MAP_SIZE; ++x) {
				map->mappings[y][x] = mappings_copy[MAP_SIZE - 1 - x][y];
			}
		}
		--turns;
	}
}

Tile* get_tile(int y, int x, Map *map) {
	return &map->tiles[map->mappings[y][x].y][map->mappings[y][x].x];
}
