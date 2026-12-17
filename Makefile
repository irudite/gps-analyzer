# Make predefines CC as "cc", so "CC ?= clang" would have no effect.
ifeq ($(origin CC),default)
CC := clang
endif

CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -g

TARGET := gps-validator
TEST_TARGET := test-nmea
SANITIZE := -fsanitize=address,undefined

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) $< -o $@

run: $(TARGET)
	./$(TARGET)

$(TEST_TARGET): test_nmea.c nmea.c nmea.h
	$(CC) $(CFLAGS) $(SANITIZE) test_nmea.c nmea.c -o $@ -lm

test: $(TEST_TARGET)
	./$(TEST_TARGET)

# macOS clang writes debug symbols to a separate .dSYM bundle.
clean:
	rm -rf $(TARGET) $(TARGET).dSYM $(TEST_TARGET) $(TEST_TARGET).dSYM
