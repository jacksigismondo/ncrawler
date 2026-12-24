#include <ncurses.h>
#include <stdlib.h>
#include "jump.h"
#include "graphics.h"
#include "logic.h"

/* TODO make this a macro */
/* TODO add dodgeable boxes */
/* TODO dynamic array of boxes */

int jump_start(int dodgeables_count) {
	erase();
	halfdelay(1);

	char* run_cycles[] = {"jump/run-1", "jump/run-2", "jump/run-3"};
	Runner runner = {.run_cycle = 0, .lane = 0};

	/* 0 is an upper obstacle, 1 is lower */
	int dodgeables[dodgeables_count];
	char* dodgeables_graphics[dodgeables_count];
	char* background_graphics[10]; // HACK FIXME
	for (int i = 0; i < sizeof(dodgeables) / sizeof(dodgeables[0]); ++i) {
		
		if ((rand() + 1) % 2) {
			dodgeables[i] = 1;
		} else {
			dodgeables[i] = 0;
		}

		if ((rand() + 1) % 2) {
			dodgeables_graphics[i] = "jump/rat";
		} else {
			dodgeables_graphics[i] = "jump/snake";
		}

		int g;
		g = (rand() + 1) % 3;
		if (g == 2) {
			background_graphics[i] = "jump/background-3";
		} else if (g == 1) {
			background_graphics[i] = "jump/background-2";
		} else if (g == 0) {
			background_graphics[i] = "jump/background-1";
		}
	}

	int background_x = 2; // + what? TODO
	int background_idx = 1;
	int iter = 0;
	int ch;
	while ((ch = getch()) != 'q') {
		erase();
		DEBUG_Y = SCREEN_Y - 1;

		switch (ch) {
			
		case KEY_UP:
			TOGGLE(runner.lane);
			break;
		case KEY_DOWN:
			TOGGLE(runner.lane);
			break;
			
		}

		

		background_x -= 3;

		if ((iter % 82) == 0) {
			++background_idx;
			background_x = 2;
		}
		
		print_graphic(1, background_x, background_graphics[background_idx - 1]);
		print_graphic(1, background_x + SCREEN_X + 2, background_graphics[background_idx]);

		runner.run_cycle = (runner.run_cycle + 1) % 3;
		if (runner.lane) {
			print_graphic(37, 15, run_cycles[runner.run_cycle]);
		} else {
			print_graphic(44, 15, run_cycles[runner.run_cycle]);
		}

		DEBUG("%d iterations", iter++);
		print_border();
		refresh();
		++iter;
	}
	erase();
}
