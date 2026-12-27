# Compiler
CXX = g++
CXXFLAGS = -O2

# Source files
SRC = main.cpp \
      src/include/boids/boid_item.cpp \
      src/include/pVector/pVector.cpp \
      src/include/quadtree/quadtree.cpp \
      src/include/screen/screen.cpp \
      src/include/flocking/flocking.cpp

# Include directories
INC_DIR = -I src/include

# Library directories and libraries
LIB_DIR = -L src/lib
LIBS = -lmingw32 -lSDL2main -lSDL2

# Build the MinGW runtime into the program, so it cannot pick up a mismatched DLL from PATH
STATIC = -static-libgcc -static-libstdc++ -Wl,-Bstatic,--whole-archive -lwinpthread -Wl,--no-whole-archive,-Bdynamic

# Output executable
OUTPUT = Test

# Target
all:
	$(CXX) $(CXXFLAGS) $(SRC) $(INC_DIR) $(LIB_DIR) $(LIBS) $(STATIC) -o $(OUTPUT)
