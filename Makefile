CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LIB_OBJ = instance.o parcours.o initialisation.o mouvement.o solveur.o
LIB = libtsp.a
EXEC = tsp

all: $(EXEC)

# bibliotheque statique : archive des fichiers objets
$(LIB): $(LIB_OBJ)
	ar rcs $@ $^

# programme de test : main.o + la bibliotheque (-lm pour sqrt)
$(EXEC): main.o $(LIB)
	$(CC) main.o -L. -ltsp -lm -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# dependances vers les .h
instance.o: instance.h
parcours.o: parcours.h instance.h
initialisation.o: initialisation.h instance.h
mouvement.o: mouvement.h parcours.h instance.h
solveur.o: solveur.h mouvement.h parcours.h instance.h
main.o: solveur.h mouvement.h parcours.h initialisation.h instance.h

.PHONY: all clean
clean:
	rm -f $(LIB_OBJ) main.o $(LIB) $(EXEC)
