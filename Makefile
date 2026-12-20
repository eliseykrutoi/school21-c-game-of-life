CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic
LDLIBS += -lncurses
PROGRAM = build/game_of_life
PATTERN ?= patterns/glider.txt

.PHONY: all run clean
all: $(PROGRAM)

$(PROGRAM): src/game_of_life.c src/life.c src/life.h Makefile | build
	$(CC) $(CPPFLAGS) $(CFLAGS) src/game_of_life.c src/life.c $(LDFLAGS) $(LDLIBS) -o $@

build:
	mkdir -p $@

run: $(PROGRAM)
	./$(PROGRAM) < $(PATTERN)

clean:
	$(RM) $(PROGRAM)
