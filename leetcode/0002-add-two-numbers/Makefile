# ---------------------------------------------------------------------------
# LeetCode 2. Add Two Numbers -- local build entry
#
# Why -include stdlib.h and -include solution.h:
#   solution.c is byte-identical to the LeetCode submission. It has no
#   #include <stdlib.h> (LeetCode injects it) and no struct ListNode
#   definition (LeetCode's editor predeclares it), so locally we inject both
#   with -include. Without them you get 'NULL' undeclared and
#   "dereferencing pointer to incomplete type".
#
# Why -std=c99:
#   solution.c declares variables after statements (`int carry=0,num;`), which
#   GCC 4.9 (Dev-C++/TDM) rejects because it still defaults to gnu90. Pinning
#   -std=c99 makes the local build match LeetCode's compiler instead of
#   failing on that default.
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
CFLAGS = -std=c99 -Wall -Wextra -g -include stdlib.h -include solution.h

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

$(TARGET): solution.c test.c solution.h
	$(CC) $(CFLAGS) solution.c test.c -o $(TARGET)

test: $(TARGET)
	$(RUN_CMD)

clean:
	-$(CLEAN_CMD)

.PHONY: all test clean
