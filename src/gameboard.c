#include <stdio.h>
#include <string.h>
#include <ncurses.h>
#include <stdlib.h>

#include "gameboard.h"

void print_map(Map *map, int map_follows_player) {

	/* Transpose back to North */
	int original_direction = map->direction;
	if (!map_follows_player)
		while (map->direction != NORTH)
			transpose_map((Coord){-1,-1}, map, 'l');

	int screen_y = 2;			/* FIXME replace magic numbers */
	int screen_x = 78;
	for (int y = 0; y < MAP_SIZE; ++y) {
		for(int x = 0; x < MAP_SIZE; ++x) {
			
			Tile tile = map->tiles[y][x];
			/* if (tile.common.revealed) */

			/* 	switch (tile.type) { */
			/* 	case T_WALL: */
			/* if (tile.common.revealed) */
			if (tile.common.revealed)
				mvaddstr(screen_y, screen_x, tile.common.graphic);
			
			screen_x += 2;		/* TODO change to strlen graphic??? */
		}
		screen_x = 78;
		screen_y += 1;
	}
	/* Transpose back to logic direction */
	if (!map_follows_player)
		while (map->direction != original_direction)
			transpose_map((Coord){-1, -1}, map, 'l');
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

/* NOTE tracked_tile returns the new tiles location */
Coord transpose_map(Coord tracked_pos, Map *map, char direction) {

	int turns;
	switch (direction) {
	case 'l':
		turns = 1;
		/* keeps the direction confined to north, east, south, and west
		 * 0, 1, 2 and 3 respectively
		 */
		map->direction = (map->direction + 1) % (WEST + 1);
		break;
	case 'b':
		turns = 2;
		map->direction = (map->direction + 2) % (WEST + 1);
		break;
	case 'r':
		turns = 3;
		map->direction = (map->direction + 3) % (WEST + 1);
		break;
	}
	
	/* Transcribe the map array */
	Tile new_tiles[MAP_SIZE][MAP_SIZE];
	int tracked_transcribed = 0;

	while (turns != 0) {
		memcpy(new_tiles, map->tiles, MAP_SIZE * MAP_SIZE * sizeof(Tile));

		for (int y = 0; y < MAP_SIZE; ++y) {
			for (int x = 0; x < MAP_SIZE; ++x) {

				/* HACK doesn't work without later logic
				 * (subtracting by 19)
				 * */
				
				/* NOTE FIXME  */
				if (!tracked_transcribed && tracked_pos.y == y && tracked_pos.x == x) {
					tracked_pos.y = MAP_SIZE - 1 - x;
					tracked_pos.x = y;
					tracked_transcribed = 1;
				}

				map->tiles[y][x] = new_tiles[MAP_SIZE - 1 - x][y];
				/* TODO just check if it's a player tile and if so update tracked_pos */
				/* TODO try not updating player_pos at all? */
			}
		}
		tracked_transcribed = 0;
		--turns;
	}
	/* HACK
	 * I don't know why the logic in the loop doesn't work
	 * but I noticed that subtracting each output from 19 (max index of map)
	 * would give me the right result.
	 * I would like to go back and try to understand later why the loop doesn't work
	 */
	tracked_pos.y = MAP_SIZE - 1 - tracked_pos.y;
	tracked_pos.x = MAP_SIZE - 1 - tracked_pos.x;

	return tracked_pos;
}

/* Reveal when moved? */
void reveal_map(int y, int x, Map *map, int reveal_size) {

	// Find how much of the array is safe to access vertically
	int lower_bound = (reveal_size < y) ? (y - reveal_size) : 0; /* HACK */
	int upper_bound = ((y + reveal_size) < MAP_SIZE - 1) ? (y + reveal_size) : MAP_SIZE - 1;
	// Find how much of the array is safe to access horizontally
	int leftward_bound = (reveal_size < x) ? (x - reveal_size) : 0;
	int rightward_bound = ((x + reveal_size) < MAP_SIZE - 1) ? (x + reveal_size) : MAP_SIZE - 1;

	for (int y = lower_bound; y <= upper_bound; ++y)
		for (int x = leftward_bound; x <= rightward_bound; ++x)
			map->tiles[y][x].common.revealed = 1;
}

Tile create_tile(int y, int x, TileType tile_type, int aux1, int aux2) {
	/* FIXME created tiles aren't automatically revealed if close to player */
	Tile tile;
	tile.type = tile_type;

	/* Generic initialization */
	tile.common.y = y;
	tile.common.x = x;
	tile.common.revealed = 0;

	/* Per type initialization */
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

		/* ch - 48 simply turns char '0' into int value 0 */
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
