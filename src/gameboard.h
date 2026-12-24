#ifndef MAP_H
#define MAP_H

#define FOR_MAP(...)							\
	for (int y = 0; y < MAP_SIZE; ++y) {		\
		for (int x = 0; x < MAP_SIZE; ++x) {	\
			__VA_ARGS__							\
				}								\
	}											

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
	char *graphic;				/* TODO change to graphic_map or remove bottom entirely */
	char *graphic_dungeon;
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

typedef struct Lever {
	int switched;
	int acting_y;
	int acting_x;
} Lever;

/* NOTE this will just transform into a path tile */
typedef struct Door {
	int shut;
	int keyed;
} Door;

/* TODO
 * skull
 * skull projectile
 * mouse
 * spider
 * key */

/* the enum list of all tiles
 * necessary for switch statements
 */
typedef enum {
	T_WALL,
	T_PATH,
	T_PLAYER,
	T_LEVER,
	T_DOOR,
} TileType;

typedef union {
	Wall wall;
	Path path;
	Player player;
	Lever lever;
	Door door;
} TileUnique;

typedef struct Tile {
	TileType type;
	TileCommon common;
	TileUnique unique;
} Tile;

typedef struct Map {
	Tile tiles[20][20];
	Coord mappings[20][20];
	int direction;
	char *name;
} Map;

void read_map(Map *map, char *file_name);

void print_map(Map *map, int map_follows_player); /* TODO Send to graphics */

void transpose_map(Map *map, int direction);

void reveal_map(int y, int x, Map *map, int reveal_size);

Tile create_tile(int y, int x, TileType tile_type, int aux1, int aux2);

Coord transpose_coord(Coord coord);

Coord transpose_coord_north(Coord coord, int direction);

Tile* get_tile(int y, int x, Map *map);

#endif // MAP_H
