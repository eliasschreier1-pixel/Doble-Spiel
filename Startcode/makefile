CC = gcc
CFLAGS = -g -Wall
LDFLAGS = -lm

ifeq ($(OS),Windows_NT)
	include makefile_windows.variables
else
	UNAME = $(shell uname)
	ifeq ($(UNAME),Linux)
		include makefile_linux.variables
	else
		include makefile_mac.variables
	endif
endif

raylibfolder = ./raylib
unityfolder = ./unity

# --------------------------
# Initiales Programm bauen (zum ausprobieren)
# --------------------------
doble_initial:
	$(CC) -o doble_initial $(BINARIES)/libdoble_complete.a

# --------------------------
# Selbst implementiertes Programm bauen
# --------------------------
program_obj_files = stack.o bintree.o numbers.o timer.o highscore.o

doble : main.o $(program_obj_files)
	$(CC) $(CFLAGS) $^ -o doble $(LDFLAGS)

$(program_obj_files): %.o: %.c
	$(CC) -c $(CFLAGS) $^ -o $@



# --------------------------
# Unit Tests
# --------------------------
test_stack: stack.o test_stack.c $(unityfolder)/unity.c
	$(CC) $(CFLAGS) -I$(unityfolder) -o runtest_stack test_stack.c stack.o $(unityfolder)/unity.c $(LDFLAGS)

test_numbers: numbers.o bintree.o stack.o test_numbers.c $(unityfolder)/unity.c
	$(CC) $(CFLAGS) -I$(unityfolder) -o runtest_numbers test_numbers.c numbers.o bintree.o stack.o $(unityfolder)/unity.c $(LDFLAGS)

test_bintree: bintree.o stack.o test_bintree.c $(unityfolder)/unity.c
	$(CC) $(CFLAGS) -I$(unityfolder) -o runtest_bintree test_bintree.c bintree.o stack.o $(unityfolder)/unity.c $(LDFLAGS)

test: test_stack test_numbers test_bintree
ifeq ($(OS),Windows_NT)
	runtest_stack.exe
	runtest_numbers.exe
	runtest_bintree.exe
else
	./runtest_stack
	./runtest_numbers
	./runtest_bintree
endif


# --------------------------
# Clean
# --------------------------
.PHONY: clean test_stack test_numbers test test_bintree

clean:
ifeq ($(OS),Windows_NT)
	del /f *.o doble.exe runtest_stack.exe runtest_numbers.exe runtest_bintree.exe
else
	rm -f *.o doble runtest_stack runtest_numbers runtest_bintree
endif