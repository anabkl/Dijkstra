CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude
TARGET = campuspath
SRC = src/main.c src/graph.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
