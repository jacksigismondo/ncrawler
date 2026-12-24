#ifndef JUMP_H
#define JUMP_H

typedef struct Runner {
	int run_cycle;
	int lane;
} Runner;


int jump_start(int dodgeables_count); /* FIXME rename */

#endif // JUMP_H
