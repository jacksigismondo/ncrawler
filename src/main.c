#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "logic.h"
#include "graphics.h"
#include "gameboard.h"
/* I don't have to explicitly source the minigames folder
 * because of CMAKE but I think it's clearer this way
 */
#include "minigames/arrow.h"
#include "minigames/fight.h"

#define toggle(x) ((x) = ((x) == 0) ? 1 : 0)

int main(int argc, char *argv[]) {

	srand(time(NULL));

	/* MAP */
	Map *map = malloc(sizeof(Map)); /* Reason to use malloc? */
	read_map(map, "1");		/* HACK return map? */
	int map_follows_player = 1;

	Coord player_pos = get_player_coord(map);
	Coord player_pos_prev = player_pos;
	reveal_map(player_pos.y, player_pos.x, map, 2);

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
	while ((ch = getch()) != 'q') { /* HACK use fgetc(stdin) */

		clock_t start_time = clock();
		DEBUG_Y = 51;			/* TODO screen_size + 1 */

		/* This will eventually just be it's own function or file */
		switch (ch) {
		case KEY_UP:
		case KEY_DOWN:
		case KEY_LEFT:
		case KEY_RIGHT:
			player_pos_prev = player_pos;
			player_pos = move_tile(player_pos, map, ch);
			/* mvprintw(DEBUG_Y++, DEBUG_X, "player_pos.y is %d and player_pos.x is %d after move_tile", player_pos.y, player_pos.x); */
			/* TODO consider making this on y change only */
			if (player_pos.y != player_pos_prev.y || player_pos.x != player_pos_prev.x) {
				reveal_map(player_pos.y, player_pos.x, map, 2);
				toggle(moved_this_loop);
			}
			break;

		case 'a':
			arrow_start(1);
			break;

		case 'r': // HACK reveal all
			/* HACK rewrite to use coords */
			reveal_map(player_pos.y, player_pos.x, map, MAP_SIZE);
			break;

		case 'f':
			/* fight_start(0, entities, entities_size); */
			break;

		case 's':
			/* map_follows_player = abs(map_follows_player - 1); */
			toggle(map_follows_player);
			break;

		/* interact */
		case ' ':
			act_on_tile(player_pos.y - 1, player_pos.x, map);
			break;

		default:
			break;
		}

		/* PRINTING */
		/* mvprintw(DEBUG_Y++, DEBUG_X, "player_pos.y is %5d and player_pos.x is %5d at end", player_pos.y, player_pos.x); */
		
		print_environment(player_pos, map);	/* HACK Consider adding player y and x if it's slow */
		print_map(map, map_follows_player);
		print_border_dungeon();

		/* INFO */
		clock_t end_time = clock();
		double elapsed_time =
			((double)(end_time - start_time) / CLOCKS_PER_SEC) * 1000.0;
		/* mvprintw(DEBUG_Y++, DEBUG_X, "Time to loop: %.3f ms\n", elapsed_time); */
	}
	endwin();
	return 0;
}
