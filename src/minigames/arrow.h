#ifndef ARROW_H
#define ARROW_H

struct runner
{
    int y;
    int x;
    int hp;
    char *graphic;
};

typedef struct Arrow {
    int y;
    int x;
    int speed;
    char *graphic;
} Arrow;

struct runner
create_runner(int hp);

Arrow
create_arrow(int delay, int location);

void
reset_arrow(Arrow *arrow, int difficulty);

int
check_arrow(Arrow *arrow, struct runner *runner);

void
arrow_start(int difficulty);

#endif // ARROW_H
