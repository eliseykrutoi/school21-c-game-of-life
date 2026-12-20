#ifndef LIFE_H
#define LIFE_H

#include <stdio.h>

#define HEIGHT 25
#define WIDTH 80

typedef struct {
    unsigned char cells[HEIGHT][WIDTH];
} Field;

int read_field(FILE *input, Field *field);
int count_neighbors(const Field *field, int row, int column);
// The current generation must stay unchanged until the next one is complete.
void next_generation(const Field *current, Field *next);

#endif
