CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
LDLIBS   = -lsfml-graphics -lsfml-window -lsfml-system

TARGET = jeu_de_la_vie
SRCS   = main.cpp AliveState.cpp DeadState.cpp ConwayRule.cpp Cell.cpp \
         Grid.cpp Game.cpp GridIO.cpp GuiMode.cpp
OBJS   = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

test: $(TARGET)
	./$(TARGET) --test

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all test clean
