CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Wpedantic -O2
LDFLAGS = -lraylib -lm -lpthread -ldl -lrt -lX11

SRC     = src/main.c src/bird.c src/pipe.c src/score.c src/game.c
TARGET  = flappy_bird

.PHONY: all run asan clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

asan: CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer
asan:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)_asan $(LDFLAGS)

clean:
	rm -f $(TARGET) $(TARGET)_asan
