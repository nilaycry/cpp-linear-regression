# Compiler specification
CXX      = g++

# Compiler flags: 
# -Wall -Wextra: Enable standard warnings
# -std=c++17: Target C++17 standard
# -I includes/: Add includes/ directory to the include search path
CXXFLAGS = -Wall -Wextra -std=c++17 -I includes/

# List of source files necessary to build the project
SRC = src/regression.cc src/normalizer.cc src/matrix.cc src/driver.cc

# Name of the output executable
TARGET   = regression

# Default target when `make` is run without arguments
all: $(TARGET)

# Build rule to compile the target executable from source files
$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

# Clean rule to remove the compiled executable binary
clean:
	 rm -f $(TARGET)
