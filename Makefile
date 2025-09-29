CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -I src
SRC_DIR = src
BIN_DIR = bin
TARGET = $(BIN_DIR)/program
SOURCES = $(SRC_DIR)/main.c $(SRC_DIR)/arraylist.c
HEADERS = $(SRC_DIR)/arraylist.h
all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)
clean:
	rm -rf $(BIN_DIR)

.PHONY: all clean
