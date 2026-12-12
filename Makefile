# Makefile du projet Crash Tech
CC = gcc
CFLAGS = -Wall -Wextra -g
EXEC = crashTech

# Fichiers a compiler. Ajouter ici les nouveaux modules, par exemple :
#   age_data.c crash_avl.c crash_data.c ui.c
SOURCES = main.c common.c year_data.c csv_reader.c age_data.c crash_avl.c crash_data.c ui.c
OBJETS = $(SOURCES:.c=.o)

all: $(EXEC)

$(EXEC): $(OBJETS)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJETS)

# Chaque .o depend de son .c et de tous les .h (recompile si un .h change)
%.o: %.c $(wildcard *.h)
	$(CC) $(CFLAGS) -c $< -o $@

# Supprime les fichiers generes par la compilation
clean:
	rm -f $(OBJETS) $(EXEC)

.PHONY: all clean
