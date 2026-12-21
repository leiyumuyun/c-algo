# ---------------------------------------------------------------------------
# LeetCode 3. Longest Substring Without Repeating Characters -- local build entry
#
# Why -include string.h:
#   solution.c is byte-identical to the LeetCode submission. It calls strlen()
#   but has no #include <string.h> (the LeetCode C environment provides it),
#   so locally we inject it. Without it, modern gcc (>= 14; WSL has 15.3)
#   fails outright with "implicit declaration of function 'strlen'" (and the
#   guessed int return type would silently truncate on x64). stdlib.h is kept
#   for consistency with the other problems; this submission itself needs
#   neither malloc nor NULL.
#
# Why -std=c99:
#   Kept for repo-wide consistency. This file's declarations all sit at the
#   top of their blocks, so gcc 4.9.2 even compiles it in its gnu90 default.
#
# There is no solution.h: this problem uses no list/tree structs.
#
# Usage:
#   Windows (no `make` here; use Dev-C++'s mingw32-make):  mingw32-make test
#   WSL / Linux:                                          make test
#
# About SHELL: under Windows mingw32-make may pick up Git's sh.exe, where
# `del` does not exist (Error 127). We pin cmd.exe and use a run command
# without the ./ prefix, so both platforms work from the same file.
# ---------------------------------------------------------------------------

CC     = gcc
CFLAGS = -std=c99 -Wall -Wextra -g -include stdlib.h -include string.h

ifeq ($(OS),Windows_NT)
SHELL     = cmd.exe
RUN_CMD   = $(TARGET)
CLEAN_CMD = del /Q $(TARGET)
else
RUN_CMD   = ./$(TARGET)
CLEAN_CMD = rm -f $(TARGET)
endif

TARGET = test.exe

all: $(TARGET)

$(TARGET): solution.c test.c
	$(CC) $(CFLAGS) solution.c test.c -o $(TARGET)

test: $(TARGET)
	$(RUN_CMD)

clean:
	-$(CLEAN_CMD)

.PHONY: all test clean
