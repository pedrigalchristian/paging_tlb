# Makefile for the paging/TLB simulator.
#
#   make          Build src/*.c into project4.out (objects go in bin/)
#   make clean    Remove objects and executables
#   make test     Print the resolved sources, objects, and flags
#
# Note: `make TEST=1` links every file in test/ into one program, which fails
# because each test has its own main(). Build a single test with, for
# example, `make TEST=1 SOURCES=test/random_integer.c`.

# Directories
# Run test script with `make TEST=1`
ifdef TEST
	SRC_DIR = test
else
	SRC_DIR := src
endif
LIB_DIR := lib
INC_DIR := include
BIN_DIR := bin

# Flags
CC := gcc
CFLAGS := -Wall -I$(INC_DIR)

# Objects
SOURCES ?= $(wildcard $(SRC_DIR)/*.c)
OBJECTS := $(SOURCES:$(SRC_DIR)/%.c=$(BIN_DIR)/%.o)
EXEC := $(SOURCES:$(SRC_DIR)/%.c=%.out)


all: $(EXEC)

test: 
	@echo $(EXEC)
	@echo $(SOURCES)
	@echo $(OBJECTS)
	@echo $(CFLAGS)
	
$(EXEC): $(OBJECTS)
	$(CC) $(OBJECTS) -L$(LIB_DIR) $(CFLAGS)  -o $@

$(OBJECTS): $(BIN_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: all clean test
clean:
	rm -rf  $(wildcard $(BIN_DIR)/*.o) $(EXEC)

