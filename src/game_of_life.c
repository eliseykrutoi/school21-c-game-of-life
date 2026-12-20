#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

#define HEIGHT 25
#define WIDTH 80

int count_neighbors(const int field[HEIGHT][WIDTH], int row, int column);
int is_alive(const int field[HEIGHT][WIDTH], int row, int column);
void field_transition(const int source[HEIGHT][WIDTH], int destination[HEIGHT][WIDTH]);
void next_generation(const int field[HEIGHT][WIDTH], int next_field[HEIGHT][WIDTH]);
void print_field(const int field[HEIGHT][WIDTH], int generation);
void clear_field(int field[HEIGHT][WIDTH]);
void read_field_from_file(int field[HEIGHT][WIDTH]);
void handleKeys(int* delay, int* isRunning);

int main() {
    int field[HEIGHT][WIDTH];

    read_field_from_file(field);

    if (freopen("/dev/tty", "r", stdin) != NULL) {
        initscr();
        cbreak();
        noecho();
        nodelay(stdscr, TRUE);
        keypad(stdscr, TRUE);

        int delay = 150;
        int isRunning = 1;
        int generation = 0;

        while (isRunning) {
            handleKeys(&delay, &isRunning);

            if (isRunning) {
                int next_field[HEIGHT][WIDTH];

                print_field(field, generation);
                next_generation(field, next_field);
                field_transition(next_field, field);
            }
            generation++;

            napms(delay);
        }

        endwin();
    }

    return 0;
}

int count_neighbors(const int field[HEIGHT][WIDTH], int row, int column) {
    int count = 0;

    for (int step_up_down = -1; step_up_down <= 1; step_up_down++) {
        for (int step_right_left = -1; step_right_left <= 1; step_right_left++) {
            if (step_up_down != 0 || step_right_left != 0) {
                int neighbor_row = (row + step_up_down + HEIGHT) % HEIGHT;
                int neighbor_column = (column + step_right_left + WIDTH) % WIDTH;

                count += field[neighbor_row][neighbor_column];
            }
        }
    }
    return count;
}

int is_alive(const int field[HEIGHT][WIDTH], int row, int column) {
    int life = 0;
    if (field[row][column] == 1) {
        life = 1;
    }

    return life;
}

void field_transition(const int source[HEIGHT][WIDTH], int destination[HEIGHT][WIDTH]) {
    for (int row = 0; row < HEIGHT; row++) {
        for (int column = 0; column < WIDTH; column++) {
            destination[row][column] = source[row][column];
        }
    }
}

void next_generation(const int field[HEIGHT][WIDTH], int next_field[HEIGHT][WIDTH]) {
    for (int row = 0; row < HEIGHT; row++) {
        for (int column = 0; column < WIDTH; column++) {
            int neighbors = count_neighbors(field, row, column);

            if (is_alive(field, row, column)) {
                if (neighbors == 2 || neighbors == 3) {
                    next_field[row][column] = 1;
                } else {
                    next_field[row][column] = 0;
                }
            } else {
                if (neighbors == 3) {
                    next_field[row][column] = 1;
                } else {
                    next_field[row][column] = 0;
                }
            }
        }
    }
}

void print_field(const int field[HEIGHT][WIDTH], int generation) {
    clear();

    for (int row = 0; row < HEIGHT; row = row + 1) {
        for (int column = 0; column < WIDTH; column = column + 1) {
            if (is_alive(field, row, column)) {
                mvaddch(row, column, 'o');
            } else {
                mvaddch(row, column, '-');
            }
        }
    }
    mvprintw(HEIGHT, 0, "                                GENERATION: %d", generation);

    refresh();
}

void clear_field(int field[HEIGHT][WIDTH]) {
    for (int row = 0; row < HEIGHT; row++) {
        for (int column = 0; column < WIDTH; column++) {
            field[row][column] = 0;
        }
    }
}

void read_field_from_file(int field[HEIGHT][WIDTH]) {
    clear_field(field);

    int row = 0;
    int column = 0;
    int check;

    while (row < HEIGHT && (check = getchar()) != EOF) {
        if (check == '\n') {
            row++;
            column = 0;
        } else if (check == ' ' || check == '\t' || check == '\r') {
        } else if (column < WIDTH) {
            if (check == 'o') {
                field[row][column] = 1;
            }
            column++;
        }
    }
}

void handleKeys(int* delay, int* isRunning) {
    int ch = getch();

    if (ch == ' ') {
        *isRunning = 0;
    } else if ((ch == 'a' || ch == 'A') && *delay > 10) {
        *delay -= 10;
    } else if ((ch == 'z' || ch == 'Z') && *delay < 500) {
        *delay += 10;
    }
}