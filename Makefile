CXX = g++
CXXFLAGS = -std=c++20 -Wall -Werror -g -MMD
EXEC = raiinet
OBJECTS = main.o link.o player.o board.o game.o
DEPENDS = ${OBJECTS:.o=.d}

${EXEC}: ${OBJECTS}
	${CXX} ${CXXFLAGS} ${OBJECTS} -o ${EXEC}

-include ${DEPENDS}

.PHONY: clean

clean:
	rm -f ${OBJECTS} ${EXEC} ${DEPENDS}

