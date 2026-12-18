# ---------------------------------------------------------------------------
# LeetCode 1. Two Sum -- local build entry
#
# Why -include stdlib.h:
#   solution.c is byte-identical to the LeetCode submission and therefore has
#   no #include <stdlib.h> (LeetCode injects it). Locally we add it with
#   -include, which keeps the file untouched and still builds with 0 warnings.
#   If you type gcc by hand without this flag you get 'NULL' undeclared.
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
CFLAGS = -Wall -Wextra -g -include stdlib.h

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