#!/bin/bash
# Build script for Paw Paradise Backend on Linux/Mac

echo ""
echo "========================================"
echo "  PAW PARADISE BACKEND - BUILD SCRIPT"
echo "========================================"
echo ""

# Check if gcc is available
if ! command -v gcc &> /dev/null; then
    echo "ERROR: GCC compiler not found!"
    echo "Please install gcc (build-essential on Ubuntu/Debian)"
    echo ""
    echo "Installation instructions:"
    echo "Ubuntu/Debian: sudo apt-get install build-essential"
    echo "CentOS/RHEL: sudo yum install gcc make"
    echo "macOS: brew install gcc"
    exit 1
fi

echo "[*] Cleaning previous builds..."
rm -f *.o paw_paradise

CFLAGS="-Wall -Wextra -std=c99 -g"

echo "[*] Compiling source files..."
echo ""
echo "Compiling with flags: $CFLAGS"
echo ""

# Compile each source file
for source in data_structures.c pet_manager.c user_manager.c application_manager.c utils.c main.c; do
    echo "Compiling $source..."
    gcc $CFLAGS -c "$source" -o "${source%.c}.o"
    if [ $? -ne 0 ]; then
        echo "ERROR: Failed to compile $source"
        exit 1
    fi
    echo "[+] Compiled $source"
done

echo ""
echo "[*] Linking object files..."
gcc $CFLAGS -o paw_paradise data_structures.o pet_manager.o user_manager.o application_manager.o utils.o main.o -lm

if [ $? -ne 0 ]; then
    echo "ERROR: Linking failed!"
    exit 1
fi

chmod +x paw_paradise

echo ""
echo "========================================"
echo "[SUCCESS] Build completed!"
echo "Executable: ./paw_paradise"
echo "========================================"
echo ""

read -p "Run the program now? (y/n) " -n 1 -r
echo
if [[ $REPLY =~ ^[Yy]$ ]]; then
    ./paw_paradise
else
    echo "To run the program, execute: ./paw_paradise"
fi
