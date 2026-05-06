# src makefile

CFLAGS := -Wall -Wextra

BUILD_DIR := ../build

SRC := $(wildcard *.c)
OBJ := $(patsubst %.c, $(BUILD_DIR)/%.o, $(SRC))
TARGET := $(BUILD_DIR)/tuya-daemon

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $^ -o $@

$(BUILD_DIR)/%.o: %.c
	mkdir $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

clean:
	$(RM) $(OBJ) $(TARGET)
	rmdir $(BUILD_DIR)