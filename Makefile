# --- Variables de compilation ---
CC = gcc
CFLAGS = -Wall -Wextra -g -I.
LDFLAGS = -lm

# --- Dossiers ---
SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin

# --- Fichiers ---
# Trouve tous les .c dans src/
SRCS = $(shell find $(SRC_DIR) -name '*.c')

# Génère les chemins des .o dans build/
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# Nom de l'exécutable
TARGET = $(BIN_DIR)/perceptron_app

# --- Règles ---

all: $(TARGET)

# Édition de liens
$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

# Compilation
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

re: clean all

.PHONY: all clean re