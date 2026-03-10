# Compiler and flags
CC      = gcc
CFLAGS  = -Wall -Wextra

# Source and target definitions
SRCS    = main.c stack_helpers.c double_linkedlist.c helpers.c commands.c data_structures.c
OBJS    = $(SRCS:.c=.o)
TARGET  = tema1

# Default target
all: $(TARGET)

# Build the final executable by linking all object files
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

# Compile each .c file into a .o file
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

pack:
	zip Tema_1_Rebeca_Popescu_312CA.zip *.c *.h Makefile README.md

# Clean up object files and the final executable
clean:
	rm -f $(OBJS) $(TARGET)

# Force make to treat these as phony targets
.PHONY: all clean
