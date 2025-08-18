# Makefile for artifactFinding project

CC = gcc
CFLAGS = -ansi -pedantic -Wall -Wextra
TARGET = artifactFinding
SRC = artifactFinding.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)
