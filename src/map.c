#include <stdio.h>
#include <string.h>
#include <ncurses.h>

#include "map.h"

void
transpose_map(Map *map, char direction)
{
    int new_arr[20][20];
    int new_revealed[20][20];
    int map_size = sizeof(map->arr) / sizeof(map->arr[0]);
    
    int turns;
    switch (direction)
    {
		// Using the same logic as player direction.
	case 'l':
	    turns = 1;
	    map->direction = (map->direction + 1) % 4;
	    break;
	case 'b':
	    turns = 2;
	    map->direction = (map->direction + 2) % 4;
	    break;
	case 'r':
	    turns = 3;
	    map->direction = (map->direction + 3) % 4;
	    break;
	default:
	    return;
    }
    // Transcribe the map array matrix.
    while (turns != 0)
    {
		memcpy(new_arr, map->arr, 20 * 20 * sizeof(int));
		memcpy(new_revealed, map->revealed, 20 * 20 * sizeof(int));
	
		for (int i = 0; i < map_size; ++i)
		{
			for (int j = 0; j < map_size; ++j)
			{
				// y = 19 - x and x = y
				map->arr[i][j] = new_arr[19 - j][i];
				map->revealed[i][j] = new_revealed[19 - j][i];
			}
		}
		turns -= 1;
    }
}

void
empty_map(Map *map)
{
    for (int i = 0; i < (sizeof(map->arr) / sizeof(map->arr[0])); ++i)
		for (int j = 0; j < (sizeof(map->arr) / sizeof(map->arr[0])); ++j)
			map->arr[i][j] = M_EMPTY;
}

void
read_map(Map *map, char *file_name)
{
    map->direction = 0;
    map->name = file_name;
	
	/* I could use strcat but I'm just getting in the habit
	 * of using this method because it's safer
	 */
	char file_path[200] = "maps/";
	snprintf(file_path + strlen(file_path), sizeof(file_path) - strlen(file_path), "%s", file_name);
	snprintf(file_path + strlen(file_path), sizeof(file_path) - strlen(file_path), "%s", ".txt");

    FILE *file_ptr = fopen(file_path, "r");
    if (file_ptr == NULL)
    {
		printf("Error: Could not find file");
		return;
    }
    // Read the file and write it to the map's array.
    int ch; // NOTE This is an int to handle EOF
    int x = 0;
    int y = 0;
    while ((ch = fgetc(file_ptr)) != EOF)
    {
		if (ch == '\n')
		{
			x = 0;
			y += 1;
			continue;
		}
		// For 'A' and up, delete the gap from ASCII 9 to A
		if (ch >= 65)
			ch -= 7;
		// Delete remaining 48 since ASCII 0 starts at 48
		ch -= 48;
		// Use this occassion to also hide the map initially.
		map->revealed[y][x] = 0;
		// Read the map code and increment x.
		map->arr[y][x++] = ch;
    }
    fclose(file_ptr);
}

void
reveal_map(int y, int x, int reveal_size, Map *map)
{
    // Peep the array for how much we can reveal x-wise.
    int leftward_bound = (reveal_size < x) ? (x - reveal_size) : 0;
    int rightward_bound = ((reveal_size + x) < 19) ? (x + reveal_size) : 19;
    // Peep the array for how much we can reveal y-wise.
    int upper_bound = (reveal_size < y) ? (y - reveal_size) : 0;
    int lower_bound = ((reveal_size + y) < 19) ? (y + reveal_size) : 19;

    for (int i = upper_bound; i <= lower_bound; ++i)
		for (int j = leftward_bound; j <= rightward_bound; ++j)
			map->revealed[i][j] = 1;
}

void
print_at_map(int y, int x, char c)
{
    mvaddch(2 + y, 78 + x, c);
    return;
}

void print_map(Map *map, int map_follows_player)
{
    // Transpose the map, print it, then transpose back
    // if this option is enabled
    int original_direction = map->direction;
    if (map_follows_player == 0)
		while (map->direction != 0)
			transpose_map(map, 'l');
	
    // Move cursor to the start of the map's location
    int y = 2;
    int x = 78;
    for (int i = 0; i < (sizeof(map->arr) / sizeof(map->arr[0])); ++i)
    {
		for (int j = 0; j < (sizeof(map->arr) / sizeof(map->arr[0])); ++j)
		{
			// Skip unrevealed tiles (by advancing two chars).
			if (map->revealed[i][j] == 0) {
				x += 2;
				continue;
			}
			int map_tile = map->arr[i][j];
			switch (map_tile)
			{
			case M_EMPTY:
				mvaddch(y, x++, '[');
				mvaddch(y, x++, ']'); // HACK Switch back to ' '
				break;
			case M_PATH:
				mvaddch(y, x++, ' ');
				mvaddch(y, x++, ' ');
				break;
			case M_PATH_SEEN:
				mvaddch(y, x++, '[');
				mvaddch(y, x++, ']');
				break;
			case M_LEVER: // TODO Inquisite the entity list // Switch from /O to
				// \0
				mvaddch(y, x++, '/');
				mvaddch(y, x++, 'O');
				break;
			case M_LOCKED_DOOR: // TODO add an unlocked state
				mvaddch(y, x++, 'L');
				mvaddch(y, x++, 'K');
				break;
			case M_PLAYER: // TODO check for direction
				mvaddch(y, x++, 'd');
				mvaddch(y, x++, '!');
				break;
			case M_STAIRS: // TODO Make entity // TODO Item that turns path into
				mvaddch(y, x++, 'z');
				mvaddch(y, x++, 'Z');
				break;
			case M_BLOCKED:
				mvaddch(y, x++, ' ');
				mvaddch(y, x++, ' ');
				break;
			case M_BLOCKED_SEEN:
				mvaddch(y, x++, 'X');
				mvaddch(y, x++, 'X');
				break;
			default:
				mvaddch(y, x++, ' ');
				mvaddch(y, x++, ' ');
				break;
			}
		}
		// Go to the next layer of the map array.
		++y;
		// Return to the start of the map's draw area.
		x = 78;
    }
    // Transpose back to original if map_follows_player = 1
    if (map_follows_player == 0)
		while (map->direction != original_direction)
			transpose_map(map, 'l');
}
