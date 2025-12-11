SFML_PATH = /opt/homebrew/Cellar/sfml@2/2.6.2_1

CXX = g++
CXXFLAGS = -std=c++17 -I$(SFML_PATH)/include
LDFLAGS  = -L$(SFML_PATH)/lib -lsfml-graphics -lsfml-window -lsfml-system


SRC = main.cpp Game.cpp paletka.cpp ball.cpp cegla.cpp gamestate.cpp menu.cpp

OUT = bin/app

all: compile

compile:
	mkdir -p bin
	$(CXX) $(SRC) $(CXXFLAGS) -o $(OUT) $(LDFLAGS)

run: $(OUT)
	./$(OUT)

clean:
	rm -f $(OUT)