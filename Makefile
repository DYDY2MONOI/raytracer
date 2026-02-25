##
## EPITECH PROJECT, 2025
## header
## File description:
## makefile
##

CXX = g++

CXXFLAGS = -std=c++11 -Wall -Wextra -O3

LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-system

SRC = 	src/main.cpp 	\
		src/vec3.cpp	\
		src/ray.cpp		\
		src/sphere.cpp	\
		src/light.cpp	\
		src/config.cpp	\
		src/renderer.cpp\
		src/plane.cpp	\
		src/triangle.cpp	\

OBJ = $(SRC:.cpp=.o)
EXEC = raytracer

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@


re: all
	@$(MAKE) clean
	@$(MAKE) all

clean:
	rm -f $(OBJ)

fclean:
	rm -f $(OBJ)
	rm -f $(EXEC)
	rm -rf coding-style-reports.log

.PHONY: all clean
