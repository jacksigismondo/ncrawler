#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "logic.h"
#include "graphics.h"
#include "map.h"
/* I don't have to explicitly source the minigames folder
 * because of CMAKE but I think it's clearer this way
 */
#include "minigames/arrow.h"
#include "minigames/fight.h"

// TODO change clear() to erase()

int
main(int argc, char *argv[])
{
	/* NCURSES INIT */
	initscr();
	raw();
	cbreak();
	keypad(stdscr, TRUE);
	nonl();
	noecho();
	
	Map *map = malloc(sizeof(Map));
	read_map(map, "1");
	int map_follows_player = 0;
	srand(time(NULL));
	// FIXME Change to malloc.
	Player player = create_player(0);
	// HACK
	int entities[] = {0, 1, 2};
	size_t entities_size = sizeof(entities)/sizeof(entities[0]);

	int ch;
	while ((ch = getch()) != 'q')
	{
		switch (ch)
		{
		case KEY_UP:
			move_player(map, &player, ch);
			break;
		case KEY_DOWN:
			move_player(map, &player, ch);
			break;
		case KEY_LEFT:
			move_player(map, &player, ch);
			break;
		case KEY_RIGHT:
			move_player(map, &player, ch);
			break;
		case 'a':
			arrow_start(1);
			break;
		case 'r':
			reveal_map(player.y, player.x, 20, map);
			break;
		case 'f':
			fight_start(0, entities, entities_size);
		case 's':
			map_follows_player = abs(map_follows_player - 1);
			break;
		default:
			break;
		}

		/* PRINTING */
		print_environment(map, &player);
		print_map(map, map_follows_player);
		print_border_dungeon();

		refresh();
	}
	endwin();
	return 0;
}
