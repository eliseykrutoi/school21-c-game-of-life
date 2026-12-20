#include "life.h"

int read_field(FILE *input, Field *field) {
    *field = (Field){0};
    int row = 0, column = 0;
    int ch;
    while (row < HEIGHT && (ch = fgetc(input)) != EOF) {
        if (ch == '\n') {
            row++;
            column = 0;
        } else if (ch != ' ' && ch != '\t' && ch != '\r' && column < WIDTH) {
            field->cells[row][column++] = (ch == 'o');
        }
    }
    return !ferror(input);
}

int count_neighbors(const Field *field, int row, int column) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue;
            int y = (row + dy + HEIGHT) % HEIGHT;
            int x = (column + dx + WIDTH) % WIDTH;
            count += field->cells[y][x];
        }
    }
    return count;
}

void next_generation(const Field *current, Field *next) {
    for (int row = 0; row < HEIGHT; row++) {
        for (int col = 0; col < WIDTH; col++) {
            int neighbors = count_neighbors(current, row, col);
            next->cells[row][col] = neighbors == 3 || (neighbors == 2 && current->cells[row][col]);
        }
    }
}
