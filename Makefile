# Nom de l'exécutable
TARGET = mon_programme

# Compilateur
CC = gcc

# Options de compilation (-I permet de trouver les headers .h)
CFLAGS = -Wall -Wextra -I.

# Localisation des fichiers sources
SRC_DIR = src/data
SOURCES = main.c $(SRC_DIR)/csv.c $(SRC_DIR)/dataset.c

# Transformation des .c en .o (fichiers objets)
OBJS = $(SOURCES:.c=.o)

# Règle principale
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Règle pour nettoyer les fichiers compilés
clean:
	rm -f $(OBJS) $(TARGET)

# Règle pour tout recompiler
re: clean $(TARGET)