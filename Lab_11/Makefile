
# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -Wall -g

# Executable name
TARGET = main

# Source files
SRCS = main.cpp Matrix.cpp

# Object files (replace .cpp with .o)
OBJS = $(SRCS:.cpp=.o)

# Default rule
all: $(TARGET)

# Link object files into executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Compile each .cpp file into .o file
%.o: %.cpp Matrix.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run the program (optional convenience target)
run: $(TARGET)
	./$(TARGET)

# Clean up build artifacts
clean:
	rm -f $(OBJS) $(TARGET)
