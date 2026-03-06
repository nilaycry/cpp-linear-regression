CXX      = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -I includes/
SRC = src/regression.cc src/normalizer.cc src/driver.cc
TARGET   = regression

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	 rm -f $(TARGET)
