#ifndef MAP_H
#define MAP_H

/* both the y and x dimension */
#define MAP_SIZE 20

#define NORTH 0
#define EAST  1
#define SOUTH 2
#define WEST  3

typedef struct Coord {
	int y, x;
} Coord;

/* COMMON/shared attributes every tile has
 * name, placement, etc
 * accessed via .common.whatever
 */
typedef struct TileCommon {
	int y, x;
	int revealed; // boolean
	char *name;
	char *description;
	char *graphic;
} TileCommon;

/* definitions of all the available tiles
 * each tile has unique values only
 */
typedef struct Wall {
	int treasure;
} Wall;

typedef struct Path {
	int walked;
} Path;

typedef struct Player {
	char name[30];
	int hp;
	int hp_max;
	int direction;
	int difficulty;
	/* TODO Armor, items, etc */
} Player;

/* the enum list of all tiles
 * necessary for switch statements
 */
typedef enum {
	T_WALL,
	T_PATH,
	T_PLAYER,
} TileType;

typedef union {
	Wall wall;
	Path path;
	Player player;
} TileUnique;

typedef struct Tile {
	TileType type;
	TileCommon common;
	TileUnique unique;
} Tile;

typedef struct Map {
	Tile tiles[20][20];
	int direction;
	char *name;
} Map;

void read_map(Map *map, char *file_name);

void print_map(Map *map, int map_follows_player); /* TODO Send to graphics */

Coord transpose_map(Coord tracked_coord, Map *map, char direction);

/* TODO rewrite with coord */
void reveal_map(int y, int x, Map *map, int reveal_size);

/* TODO rewrite with coord */
Tile create_tile(int y, int x, TileType tile_type, int aux1, int aux2);

#endif // MAP_H
