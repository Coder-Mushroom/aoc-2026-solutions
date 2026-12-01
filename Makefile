# Compiler config
CC=gcc
CFLAGS=-std=gnu11 -Wunused -Wall -g -O0
CC_LIB=-lc -lm

DAY=

# Directories
SRC=src
LIB=$(SRC)/lib
OBJ=.obj
LIB_OBJ=$(OBJ)/lib
BIN=bin

# Testing config
TESTS=tests

# Sources
SRCS=$(wildcard $(SRC)/*.c)
LIBS=$(wildcard $(LIB)/*.c)
OBJS=$(patsubst $(SRC)/%.c, $(OBJ)/%.o, $(SRCS))
LIB_OBJS=$(patsubst $(LIB)/%.c, $(LIB_OBJ)/%.o, $(LIBS))

all: init_dirs $(LIB_OBJS)
	@if [ -z "$(DAY)" ]; then echo "Please specify AoC 2026 day number (DAY=XX; prepend zero if less than 10)" && exit 1; fi
	$(CC) $(CFLAGS) $(CC_LIB) -c $(SRC)/day-$(DAY).c -o $(OBJ)/day-$(DAY).o
	$(CC) $(CFLAGS) $(CC_LIB) $(LIB_OBJS) $(OBJ)/day-$(DAY).o -o $(BIN)/day-$(DAY)
	@echo "done compiling day-$(DAY) (into $(BIN) directory)"

clean:
	@if [ -d ./$(OBJ) ]; then rm -rf ./$(OBJ); fi
	@if [ -d ./$(BIN) ]; then rm -rf ./$(BIN); fi
	@echo "done cleaning"

init_dirs:
	@if [ ! -d ./$(OBJ) ]; then mkdir -p ./$(LIB_OBJ); fi
	@if [ ! -d ./$(BIN) ]; then mkdir -p ./$(BIN); fi

$(OBJ)/%.o: $(SRC)/%.c
	$(CC) $(CFLAGS) $(CC_LIB) -c $< -o $@

$(LIB_OBJ)/%.o: $(LIB)/%.c
	$(CC) $(CFLAGS) $(CC_LIB) -c $< -o $@
