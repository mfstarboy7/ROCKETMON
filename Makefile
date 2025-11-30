# Windows-Compatible Makefile for GTK4
CC = gcc
CFLAGS = -g
BUILD_DIR = build

# We are using GTK4 to match the C code
GTK_CFLAGS := $(shell pkg-config --cflags gtk4)
GTK_LIBS   := $(shell pkg-config --libs gtk4)

TARGET = $(BUILD_DIR)/rocketmon.exe

all: dir $(TARGET)

$(TARGET): $(BUILD_DIR)/rocketmon.o $(BUILD_DIR)/rocketsim.o
	$(CC) $(CFLAGS) -o $@ $^ $(GTK_LIBS)

$(BUILD_DIR)/rocketmon.o: rocketmon.c
	$(CC) $(CFLAGS) -c $< -o $@ $(GTK_CFLAGS)

$(BUILD_DIR)/rocketsim.o: rocketsim.c
	$(CC) $(CFLAGS) -c $< -o $@

dir:
	if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)

.PHONY: clean
clean:
	if exist $(BUILD_DIR) del /Q $(BUILD_DIR)\*.*