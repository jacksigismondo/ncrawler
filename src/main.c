#include <ctype.h>
#include <ncurses.h>
#include <stdalign.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "logic.h"
#include "graphics.h"
#include "gameboard.h"

/* I don't have to explicitly source the minigames folder
 * because of CMAKE but I think it's clearer this way
 */
#include "minigames/jump.h"
#include "minigames/arrow.h"
/* #include "minigames/fight.h" */

int main(int argc, char *argv[]) {

	srand(time(NULL));

	/* map */
	Map *map = malloc(sizeof(Map)); /* TODO reason to use malloc? */
	read_map(map, "1");		/* HACK return map? */
	int map_follows_player = 1;

	/* player initialization */
	Coord player_position = get_player_coord(map);
	reveal_map(player_position.y, player_position.x, map, 2);

	/* NCURSES INIT */
	initscr();
	raw();
	cbreak();
	keypad(stdscr, TRUE);
	nonl();
	noecho();

	int ch;
	int moved_this_loop;
	time_t loop_time = 0;

	INIT_GRAPHICS();

	Graphic g = G_RAT;

	while ((ch = getch()) != 'q') {
		erase();
		DEBUG_Y = SCREEN_Y + 1;
		moved_this_loop = 0;

		clock_t start_time = clock();
		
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
		print_border_dungeon();

		/* HACK */
		/* print_read_graphic(20, 20, g); */
		dir("jump");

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
