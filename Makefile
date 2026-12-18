dungeon: build/main.o build/game.o build/character.o build/item.o build/monster.o build/player.o build/room.o build/utils.o 
	clang++ -std=c++20 build/main.o build/game.o build/character.o build/item.o build/monster.o build/player.o build/room.o build/utils.o -o dungeon

build/main.o: src/main.cpp
	mkdir -p build
	clang++ -std=c++20 -Wall -Wextra -Wshadow -c src/main.cpp -o build/main.o

build/game.o: src/game.cpp
	mkdir -p build
	clang++ -std=c++20 -Wall -Wextra -Wshadow -c src/game.cpp -o build/game.o
	
build/character.o: src/character.cpp
	mkdir -p build
	clang++ -std=c++20 -Wall -Wextra -Wshadow -c src/character.cpp -o build/character.o
	
build/item.o: src/item.cpp
	mkdir -p build
	clang++ -std=c++20 -Wall -Wextra -Wshadow -c src/item.cpp -o build/item.o
	
build/monster.o: src/monster.cpp
	mkdir -p build
	clang++ -std=c++20 -Wall -Wextra -Wshadow -c src/monster.cpp -o build/monster.o
	
build/player.o: src/player.cpp
	mkdir -p build
	clang++ -std=c++20 -Wall -Wextra -Wshadow -c src/player.cpp -o build/player.o
	
build/room.o: src/room.cpp
	mkdir -p build
	clang++ -std=c++20 -Wall -Wextra -Wshadow -c src/room.cpp -o build/room.o
	
build/utils.o: src/utils.cpp
	mkdir -p build
	clang++ -std=c++20 -Wall -Wextra -Wshadow -c src/utils.cpp -o build/utils.o