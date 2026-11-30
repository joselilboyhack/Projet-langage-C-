CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LIB_OBJ = distance.o instance.o tournee.o init.o mouvement.o solveur.o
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
distance.o: distance.h
instance.o: instance.h distance.h
tournee.o: tournee.h instance.h distance.h
init.o: init.h instance.h distance.h
mouvement.o: mouvement.h tournee.h instance.h distance.h
solveur.o: solveur.h mouvement.h tournee.h instance.h distance.h
main.o: solveur.h mouvement.h tournee.h init.h instance.h distance.h

.PHONY: all clean
clean:
	rm -f $(LIB_OBJ) main.o $(LIB) $(EXEC)
