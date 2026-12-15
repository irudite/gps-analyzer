# Make predefines CC as "cc", so "CC ?= clang" would have no effect.
ifeq ($(origin CC),default)
CC := clang
endif

CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -g

TARGET := gps-validator

.PHONY: all run clean

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) $< -o $@

run: $(TARGET)
	./$(TARGET)

# macOS clang writes debug symbols to a separate .dSYM bundle.
clean:
	rm -rf $(TARGET) $(TARGET).dSYM
