CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror
CPPFLAGS ?=
LDFLAGS ?=

SRC := src/main.c src/game.c src/story.c src/input.c src/save.c
OBJ := $(SRC:.c=.o)
BIN := epic-quest

.PHONY: all test clean

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ) $(LDFLAGS)

src/%.o: src/%.c src/game.h src/story.h src/input.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

test: $(BIN)
	./tests/run_tests.sh

clean:
	rm -f $(OBJ) $(BIN) epic-quest.save
