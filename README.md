# Conway’s Game of Life in C

**School 21 Intensive · D12P02 · Team project**

We built a terminal simulation of Conway’s Game of Life in C with ncurses. The board wraps in both directions. A glider that crosses the right edge reappears on the left, and the same happens at the top and bottom.

![Five generations of a glider moving one cell down and to the right](./docs/glider.svg)

After four generations the glider has its original shape again, one row down and one column to the right. On this 80 × 25 board, it returns to its starting position after 1,600 generations.

[Original team implementation](https://github.com/eliseykrutoi/school21-c-game-of-life/blob/0193121eb4ac8562d01ec22a7ece01807ebd0756/src/game_of_life.c) · [See the current source](https://github.com/eliseykrutoi/school21-c-game-of-life/tree/main/src)

## My contribution

I’m Elisei Lebedev. I implemented neighbor counting, cell state checks and the generation update in the team version. I also worked on rendering the board and reading the initial pattern from a file. We integrated our code into a single C program during the intensive.

## Run it

Use a C11 compiler, Make and the ncurses development headers and library. Open a terminal at least 80 columns wide and 26 rows high. From the repository root, run the glider with one command.

```sh
make run
```

| Key | Action |
| --- | --- |
| `A` | Speed up by reducing the delay by 10 ms |
| `Z` | Slow down by increasing the delay by 10 ms |
| `P` | Pause or resume |
| `Space` | Quit |

The initial delay is 150 ms. It can range from 10 to 500 ms. The simulation waits if the terminal becomes too small.

### Try a different pattern

```sh
make run PATTERN=patterns/blinker.txt
make run PATTERN=patterns/block.txt
```

The [blinker](./patterns/blinker.txt) alternates between a row and a column. The [block](./patterns/block.txt) stays still. To design a pattern, use `o` for a live cell and `-` for an empty cell, with one board row per line. The program reads the pattern from standard input and then switches to the terminal for keyboard controls.

```sh
make
./build/game_of_life < patterns/glider.txt
```

Use `make clean` to remove the executable.

## Changes after the intensive

The current version separates the [simulation](./src/life.c) from the [terminal interface](./src/game_of_life.c). The team version copied the next generation into the current board after each update. The revision swaps two board pointers once all cells have been computed. That keeps updates simultaneous and avoids copying 2,000 cells per generation.

The revision also adds pause and resume, terminal size handling, a Makefile and three example patterns.

## Verification

The revised simulation matched the team implementation on 100 random boards and 1,607 generation updates across the example patterns. Local checks also exercised all 512 possible cell neighborhoods at each of the four corners. The checks passed in standard and sanitizer builds. Keyboard controls and resizing were tested in a pseudo-terminal.

[Previous project · Structs and a Linked Stack in C](https://github.com/eliseykrutoi/school21-c-structs-and-stack)
