#define _POSIX_C_SOURCE 200809L
#include <ncurses.h>
#include <stdio.h>
#include <unistd.h>

#include "life.h"

enum { MIN_DELAY = 10, MAX_DELAY = 500, START_DELAY = 150, STEP = 10 };

static void print_field(const Field *field, unsigned long generation, int delay, int paused) {
    erase();
    if (LINES < HEIGHT + 1 || COLS < WIDTH) {
        mvprintw(0, 0, "Resize to at least %d x %d. Space quits.", WIDTH, HEIGHT + 1);
    } else {
        for (int row = 0; row < HEIGHT; row++) {
            for (int col = 0; col < WIDTH; col++) {
                int cell = field->cells[row][col] ? ('o' | A_BOLD) : ('-' | A_DIM);
                mvaddch(row, col, cell);
            }
        }
        mvprintw(HEIGHT, 0, "Gen %lu | %d ms | A faster  Z slower  P %s  Space quit",
                 generation, delay, paused ? "resume" : "pause");
    }
    refresh();
}

static void simulate(Field *current, Field *next) {
    unsigned long generation = 0;
    int delay = START_DELAY, paused = 0;
    for (;;) {
        print_field(current, generation, delay, paused);
        int ready = LINES >= HEIGHT + 1 && COLS >= WIDTH;
        timeout(paused || !ready ? -1 : delay);
        int key = getch();
        if (key == ' ') break;
        if ((key == 'a' || key == 'A') && delay > MIN_DELAY) delay -= STEP;
        if ((key == 'z' || key == 'Z') && delay < MAX_DELAY) delay += STEP;
        if (key == 'p' || key == 'P') paused = !paused;
        if (key == ERR && ready && !paused) {
            next_generation(current, next);
            Field *old = current;
            current = next;
            next = old;
            generation++;
        }
    }
}

int main(void) {
    Field first, second;
    if (isatty(STDIN_FILENO)) {
        fputs("Run with a pattern, e.g. ./build/game_of_life < patterns/glider.txt\n", stderr);
        return 1;
    }
    if (!read_field(stdin, &first)) {
        perror("Could not read the initial field");
        return 1;
    }
    if (!isatty(STDOUT_FILENO) || !freopen("/dev/tty", "r", stdin)) {
        fputs("Run the simulation in an interactive terminal.\n", stderr);
        return 1;
    }

    SCREEN *screen = newterm(NULL, stdout, stdin);
    if (!screen) {
        fputs("Could not initialize ncurses. Check your TERM setting.\n", stderr);
        return 1;
    }
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    simulate(&first, &second);
    endwin();
    delscreen(screen);
    return 0;
}
