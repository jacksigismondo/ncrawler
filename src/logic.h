#ifndef LOGIC_H
#define LOGIC_H

#include "gameboard.h"

#define TOGGLE(x) ((x) = ((x) == 0) ? 1 : 0)

#define REPEAT(x, ...) \
	for (int _i = 0; _i < x; ++_i) { __VA_ARGS__ }

int move_tile(int y, int x, Map *map, int direction);

Coord get_player_coord(Map *map);

void print_environment(int y, int x, Map *map);

void act_on_tile(int y, int x, Map *map);

#endif // LOGIC_H
