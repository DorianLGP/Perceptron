# ==========================================
#   Makefile - Projet Perceptron C
# ==========================================

# --- 1. Variables de Compilation ---
CC = gcc
CFLAGS = -Wall -Wextra -g -Isrc -Isrc/interface -Isrc/data -Isrc/perceptron -Isrc/stats -Isrc/viz
LDFLAGS = -lm

# --- 2. Architecture des Dossiers ---
SRC_DIR = src
BUILD_DIR = build

BIN_NAME = perceptron

# Liste des sous-modules (dossiers dans src/)
MODULES = interface data perceptron stats viz


SRC_DIRS = $(SRC_DIR) $(addprefix $(SRC_DIR)/, $(MODULES))
SRCS = $(foreach dir, $(SRC_DIRS), $(wildcard $(dir)/*.c))
OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))


all: directories $(BIN_NAME)


$(BIN_NAME): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)
	@echo "Compilation terminée ! Lance-le avec : ./$(BIN_NAME)"


$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@


directories:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p models/perceptron

clean:
	rm -rf $(BUILD_DIR) $(BIN_NAME)

re: clean all

run: all
	./$(BIN_NAME)

memcheck: all
	valgrind --leak-check=full --show-leak-kinds=all ./$(BIN_NAME)

.PHONY: all clean re run directories memcheck
