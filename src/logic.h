#ifndef LOGIC_H
#define LOGIC_H

#include "gameboard.h"

/* TODO remove dummy entity stuff */

typedef enum EntityCode
{
    E_SKULL,
    E_SKULLSHOOTER,
    E_MOUSE,  
    E_SPIDER,
} EntityCode;

typedef struct Entity { // FIXME
    int id;
    int type;
    char name[20];
    char description[30];
    void *object;

} Entity;

typedef enum EntityType { // FIXME
	E_PLAYER,
	E_KEY,
} EntityType;

typedef struct key // TODO remove
{
	int init_coord[2];
	int unlock_coord[2];

	int picked_up; // Bool

} Key;

/* TODO see if needed */
/* void update_entities_from_map(Map *map, Player *player /\* entities *\/); */

/* TODO change this to work with any tile, not just player */
/* TODO probably just change this to the actual struct tile? */
Coord move_tile(Coord tile, Map *map, int key);

Coord get_player_coord(Map *map);
void print_environment(Coord coord, Map *map);

/* wrapper function for tile interaction */
void act_on_tile(int y, int x, Map *map);



#endif // LOGIC_H
