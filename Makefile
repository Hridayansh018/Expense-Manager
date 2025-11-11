CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
SRC = src
OBJ = build
SRCS = $(wildcard $(SRC)/*.cpp)
OBJS = $(patsubst $(SRC)/%.cpp,$(OBJ)/%.o,$(SRCS))
TARGET = expense-manager

all: $(TARGET)

$(OBJ)/%.o: $(SRC)/%.cpp | $(OBJ)
	$(CXX) $(CXXFLAGS) -I$(SRC) -c $< -o $@

$(OBJ):
	mkdir -p $(OBJ)
	mkdir -p data

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

clean:
	rm -rf $(OBJ) $(TARGET)

.PHONY: all clean
