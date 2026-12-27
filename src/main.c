#include <ncurses.h>
#include <stdalign.h> /* TODO see where this came from, cmake? lsp? */
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <string.h>

#include "logic.h"
#include "graphics.h"
#include "gameboard.h"

#include "minigames/jump.h"
#include "minigames/arrow.h"
/* #include "minigames/fight.h" */

int main(int argc, char *argv[]) {

	/* map */
	Map *map = malloc(sizeof(Map)); /* TODO reason to use malloc? */
	read_map(map, "1");		/* HACK return map? */
	int map_follows_player = 1;

	/* player initialization */
	Coord player_position = get_player_coord(map);
	reveal_map(player_position.y, player_position.x, map, 2);

	srand(time(NULL));

	/* NCURSES INIT */
	initscr();
	raw();
	cbreak();
	keypad(stdscr, TRUE);
	nonl();
	noecho();
	load_graphics("common");
	load_graphics("dungeon");

	int ch;
	int moved_this_loop;
	time_t loop_time = 0;

	
	
	
	while ((ch = getch()) != 'q') {
		erase();
		DEBUG_Y = SCREEN_Y + 1;
		moved_this_loop = 0;

		clock_t start_time = clock();

		print_border_dungeon();	/* NOTE don't call all the time */

		/* TODO this will eventually just be it's own function or file */
		switch (ch) {

		case KEY_UP:
			if (move_tile(player_position.y, player_position.x, map, NORTH)) {
				--player_position.y;
				TOGGLE(moved_this_loop);
			}
			break;
			
		case KEY_DOWN:
			if (move_tile(player_position.y, player_position.x, map, SOUTH)) {
				++player_position.y;
				TOGGLE(moved_this_loop);
			}
			break;

		case KEY_LEFT:
			move_tile(player_position.y, player_position.x, map, WEST);
			REPEAT(3, player_position = transpose_coord(player_position););
			break;
	
		case KEY_RIGHT:
			move_tile(player_position.y, player_position.x, map, EAST);
			player_position = transpose_coord(player_position);
			break;
		
		case 'r': // HACK reveal all
			reveal_map(player_position.y, player_position.x, map, MAP_SIZE);
			break;

		case 's':
			TOGGLE(map_follows_player);
			break;

			/* interact */
		case ' ':
			act_on_tile(player_position.y - 1, player_position.x, map);
			break;

		case 'a':
			arrow_start(1);
			break;

		case 'f':
			/* fight_start(0, entities, entities_size); */
			break;

		case 'j':
			jump_start(10);

		default:
			break;
		}
		reveal_map(player_position.y, player_position.x, map, 2);
		
		/* printing */
		print_environment(player_position.y, player_position.x, map);
		print_map(map, map_follows_player);
		
		/* info */
		clock_t end_time = clock();
		double elapsed_time =
			((double)(end_time - start_time) / CLOCKS_PER_SEC) * 1000.0;
		/* DEBUG("Time to loop: %.3f ms\n", elapsed_time); */

		refresh();
	}
	endwin();
	return 0;
}
