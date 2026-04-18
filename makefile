PokemonsBattles: LinkedList.o MaxHeap.o pokemon.o BattleByCategory.o PokemonsBattleCenter.o
	gcc LinkedList.o MaxHeap.o pokemon.o BattleByCategory.o PokemonsBattleCenter.o -o PokemonsBattles
	
LinkedList.o: LinkedList.h LinkedList.c
	gcc -c LinkedList.c

MaxHeap.o: MaxHeap.h MaxHeap.c
	gcc -c MaxHeap.c

pokemon.o: pokemon.h pokemon.c
	gcc -c pokemon.c

BattleByCategory.o: MaxHeap.h LinkedList.h BattleByCategory.h BattleByCategory.c
	gcc -c BattleByCategory.c

PokemonsBattleCenter.o: BattleByCategory.h LinkedList.h MaxHeap.h pokemon.h PokemonsBattleCenter.c
	gcc -c PokemonsBattleCenter.c

clean:
	rm -f LinkedList.o MaxHeap.o pokemon.o BattleByCategory.o PokemonsBattleCenter.o PokemonsBattles