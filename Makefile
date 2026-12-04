CXXFLAGS = -std=c++20 -fmodules-ts -Wall -Wextra
OBJECTS = player.o board.o board-impl.o game.o game-impl.o controller.o controller-impl.o main.o

watopoly: $(OBJECTS)
	$(CXX) $(OBJECTS) -o watopoly

board.o: player.o
board-impl.o: board.o player.o
game.o: board.o player.o
game-impl.o: game.o board.o player.o
controller-impl.o: controller.o game.o player.o
main.o: controller.o

%.o: %.cc
	$(CXX) $(CXXFLAGS) -c $<

.PHONY: clean
clean:
	rm -rf $(OBJECTS) watopoly gcm.cache