
CC = gcc
CFLAGS = -fopenmp -Wall -Wextra -std=c99
LDFLAGS = -fopenmp -lm
SERVER_CFLAGS = -fopenmp -Wall -Wextra -std=c99 -I./include
SERVER_LDFLAGS = -fopenmp -lm -lcurl

# Default target
all: prime_computer server

# Build the prime computation library
prime_computer: src/prime_computer.c
	$(CC) $(CFLAGS) -c src/prime_computer.c -o build/prime_computer.o

# Build the HTTP server
server: src/server.c build/prime_computer.o
	$(CC) $(SERVER_CFLAGS) src/server.c build/prime_computer.o -o build/server $(SERVER_LDFLAGS)

# Create build directory
build:
	mkdir -p build

# Clean build artifacts
clean:
	rm -rf build

# Run the server
run: all
	./build/server

# Install dependencies (for Windows, you may need to install via other means)
install-deps:
	@echo "Please install libcurl development libraries"
	@echo "On Ubuntu/Debian: sudo apt-get install libcurl4-openssl-dev"
	@echo "On Windows: Download from https://curl.se/windows/"

.PHONY: all clean run install-deps
