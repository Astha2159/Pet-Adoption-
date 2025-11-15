# Makefile for Paw Paradise Pet Adoption Backend
# Compilation: make
# Run: make run
# Clean: make clean

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LDFLAGS = -lm

# Source files
SOURCES = main.c data_structures.c pet_manager.c user_manager.c application_manager.c utils.c
OBJECTS = $(SOURCES:.c=.o)
EXECUTABLE = paw_paradise

# Default target
all: $(EXECUTABLE)

# Link object files to create executable
$(EXECUTABLE): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(EXECUTABLE) $(OBJECTS) $(LDFLAGS)
	@echo "✓ Build successful: $(EXECUTABLE)"

# Compile source files to object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
	@echo "✓ Compiled $<"

# Run the program
run: $(EXECUTABLE)
	./$(EXECUTABLE)

# Run with debug output
debug: CFLAGS += -DDEBUG
debug: clean $(EXECUTABLE)
	@echo "Debug build complete"

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(EXECUTABLE)
	@echo "✓ Cleaned build artifacts"

# Show help
help:
	@echo "Available targets:"
	@echo "  make          - Build the project"
	@echo "  make run      - Build and run the project"
	@echo "  make clean    - Remove build artifacts"
	@echo "  make debug    - Build with debug symbols"
	@echo "  make help     - Show this help message"

.PHONY: all run debug clean help
