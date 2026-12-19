CXX = g++
CXXFLAGS = -Wall -Wextra -Wpedantic -std=c++17

TARGET = birigui

SRC = main.cpp menu.cpp cidade.cpp problema.cpp entrada.cpp
OBJ = $(SRC:.cpp=.o)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET) $(TARGET).exe

.PHONY: clean
