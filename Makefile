CC = gcc

CFLAGS = -Wall -Wextra -std=c99
LDFLAGS = -lraylib -lopengl32 -lgdi32 -lwinmm

SRC = $(wildcard src/*.c)
TARGET = src/game.exe

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	cd src && game.exe

clean:
	del /f /q $(TARGET)

.PHONY: all run clean