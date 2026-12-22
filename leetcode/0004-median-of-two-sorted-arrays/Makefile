# ---------------------------------------------------------------------------
# LeetCode 4. Median of Two Sorted Arrays -- local build entry
#
# Why NO -include is needed here (unlike 0002/0003):
#   solution.c is byte-identical to the LeetCode submission, and this time the
#   submission itself carries `#include<limits.h>` for INT_MIN/INT_MAX. It uses
#   no stdlib symbols and no list/tree structs, so neither -include stdlib.h,
#   -include string.h nor -include solution.h is required (verified: it builds
#   clean on gcc 4.9.2 and gcc 15.3 without any -include). We still inject
#   stdlib.h for repo-wide CFLAGS consistency; it is a no-op here.
#
# Why -std=c99:
#   Kept for consistency across the repo. (See README notes -- checked whether
#   gcc 4.9.2 also takes this file in its gnu90 default.)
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
CFLAGS = -std=c99 -Wall -Wextra -g -include stdlib.h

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
