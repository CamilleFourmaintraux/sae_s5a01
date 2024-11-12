# Variables
CC = gcc
CFLAGS = -Wall -Wextra -Werror # Options de compilation

# Cible principale pour créer l'exécutable
rivmul:
	$(CC) $(CFLAGS) -o rivmul rivmul.c

# Nettoyage des fichiers objets et de l'exécutable
clean:
	rm -f rivmul