CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LDFLAGS = -lm

SRC_DIR = src
TEST_DIR = tests
BUILD_DIR = build

SRCS = $(SRC_DIR)/calculator.c $(SRC_DIR)/medal.c

.PHONY: all test test_calculator test_medal clean

all: test

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/test_calculator: $(TEST_DIR)/test_calculator.c $(SRC_DIR)/calculator.c $(SRC_DIR)/calculator.h $(TEST_DIR)/test_framework.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $(TEST_DIR)/test_calculator.c $(SRC_DIR)/calculator.c $(LDFLAGS)

$(BUILD_DIR)/test_medal: $(TEST_DIR)/test_medal.c $(SRC_DIR)/medal.c $(SRC_DIR)/medal.h $(TEST_DIR)/test_framework.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $(TEST_DIR)/test_medal.c $(SRC_DIR)/medal.c $(LDFLAGS)

test_calculator: $(BUILD_DIR)/test_calculator
	@./$(BUILD_DIR)/test_calculator

test_medal: $(BUILD_DIR)/test_medal
	@./$(BUILD_DIR)/test_medal

test: $(BUILD_DIR)/test_calculator $(BUILD_DIR)/test_medal
	@echo ""
	@echo "Running all tests..."
	@echo ""
	@./$(BUILD_DIR)/test_calculator
	@echo ""
	@./$(BUILD_DIR)/test_medal

clean:
	rm -rf $(BUILD_DIR)
