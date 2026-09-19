CC      = cc
CLIBS   = -lc
CFLAGS  = -g -W -Wall -Werror -Wextra -Wpedantic -std=c89
<<<<<<< HEAD
INCLUDE = -Ilib
SOURCES = lib/matrix.c
=======
SOURCES = lib/linearsystems.c
>>>>>>> f2255a3 (Criar 'biblioteca' chamada 'linearsystems')

clear:
	find bin -type f -name "*.o" -delete

chase:
	valgrind -s --leak-check=full --show-leak-kinds=all ./bin/choleskydecomposition.o

%:
	$(CC) $(CLIBS) $(CFLAGS) $(INCLUDE) $(SOURCES) src/$@.c -o bin/$@.o

.PHONY: clear
