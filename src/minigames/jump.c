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

	load_graphics("jump");

	char* run_cycles[] = {"run-1", "run-2", "run-3"};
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
			dodgeables_graphics[i] = "rat";
		} else {
			dodgeables_graphics[i] = "snake";
		}

		int background;
		background = (rand() + 1) % 3;
		if (background == 2) {
			background_graphics[i] = "background-3";
		} else if (background == 1) {
			background_graphics[i] = "background-2";
		} else if (background == 0) {
			background_graphics[i] = "background-1";
		}
	}

	int background_x = 2; // + what? TODO
	int background_idx = 1;
	int iter = 0;
	int ch;
	while ((ch = getch()) != 'q') {
		erase();
		DEBUG_Y = SCREEN_Y - 1;	/* TODO find a better way to reset this, maybe in the DEBUG macro? */
		
		print_border();
		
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
			/* print_graphic(37, 15, run_cycles[runner.run_cycle]); */
			print_graphic(37, 15, run_cycles[runner.run_cycle]);
			refresh();
			
		} else {
			/* print_graphic(44, 15, run_cycles[runner.run_cycle]); */
			print_graphic(44, 15, run_cycles[runner.run_cycle]);
			refresh();
		}

		DEBUG("%d iterations", iter++);
		
		/* HACK */
		print_graphic(0, 20, "rat");
		print_graphic(48, 20, "rat");
		print_graphic(20, -10, "rat");
		print_graphic(30, 100, "rat");
		refresh();
		++iter;
	}
	erase();
	/* HACK */
	return 1;
}
