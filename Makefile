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

# >>> MODIFICATION ICI : Nom de l'exécutable <<<
BIN_NAME = perceptron

# Liste des sous-modules (dossiers dans src/)
MODULES = interface data perceptron stats viz

# --- 3. Découverte Automatique des Sources ---
SRC_DIRS = $(SRC_DIR) $(addprefix $(SRC_DIR)/, $(MODULES))
SRCS = $(foreach dir, $(SRC_DIRS), $(wildcard $(dir)/*.c))
OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))

# --- 4. Règles Principales ---

all: directories $(BIN_NAME)

# Édition des liens
$(BIN_NAME): $(OBJS)
	@echo "🔄 Édition des liens..."
	$(CC) $(OBJS) -o $@ $(LDFLAGS)
	@echo "✅ Compilation terminée ! Lance-le avec : ./$(BIN_NAME)"

# Compilation des objets
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@echo "🔨 Compilation de $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# --- 5. Utilitaires ---

directories:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p models/perceptrons

clean:
	@echo "🧹 Nettoyage..."
	rm -rf $(BUILD_DIR) $(BIN_NAME)

re: clean all

run: all
	@echo "🚀 Lancement..."
	./$(BIN_NAME)

memcheck: all
	valgrind --leak-check=full --show-leak-kinds=all ./$(BIN_NAME)

.PHONY: all clean re run directories memcheck