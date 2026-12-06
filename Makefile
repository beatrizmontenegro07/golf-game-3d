# Golf Game 3D
#   make       -> compila ./golf
#   make run   -> compila e executa
#   make clean -> apaga o executável
# Dependências (Ubuntu): sudo apt install g++ freeglut3-dev libglu1-mesa-dev

CXX      = g++
CXXFLAGS = -Wall -O2
LIBS     = -lglut -lGLU -lGL -lm

SRC = $(wildcard src/*.cpp)
HDR = $(wildcard src/*.h)

golf: $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) $(SRC) -o golf $(LIBS)

run: golf
	./golf

clean:
	rm -f golf

.PHONY: run clean
