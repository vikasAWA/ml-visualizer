CC = gcc
CFLAGS = -Wall -Wextra \
				 $(shell pkg-config --cflags sdl3) -Iinclude
LIBS = $(shell pkg-config --libs sdl3) -lm

TARGET = ml-visualizer 
PLAYGROUND = vector2_playground

SRC = src/main.c src/math/vector2.c

PLAYGROUND_SRC = examples/vector2_playground/main.c \
	src/math/vector2.c \
	src/core/app.c \
	src/math/coordinates.c

build:
		$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LIBS)

build-playground:
		$(CC) $(CFLAGS) $(PLAYGROUND_SRC) -o $(PLAYGROUND) $(LIBS)

run: build
		./$(TARGET)

playground: build-playground
		./$(PLAYGROUND)

clean:
	rm -f $(TARGET) $(PLAYGROUND)

.PHONY: build build-playground run playground clean



