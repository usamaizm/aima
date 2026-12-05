CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -O2
TARGET := aima

.PHONY: all test clean
all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) main.c -o $@

test: $(TARGET)
	@set -eu; first=$$(mktemp); second=$$(mktemp); \
	trap 'rm -f "$$first" "$$second"' EXIT HUP INT TERM; \
	./$(TARGET) > "$$first"; \
	./$(TARGET) > "$$second"; \
	cmp "$$first" "$$second"; \
	grep -q "completed successfully" "$$first"; \
	test "$$(grep -c '^Iteration ' "$$first")" -eq 5; \
	grep -q '^Iteration 5: observations=5 knowledge=15 vision=54x54 vocabulary=79 objects=5 tokens=65 reward=0.98 learning_rate=0.0951$$' "$$first"

clean:
	rm -f $(TARGET)
