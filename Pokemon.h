#ifndef ADVANCED_PROGRAMING_POKEMON_H
#define ADVANCED_PROGRAMING_POKEMON_H
#include "Defs.h"

typedef struct pokemon_type {
	char *name;
	int num_of_pokemons;
	struct pokemon_type **effective_against_me;
	struct pokemon_type **effective_against_others;
	int num_of_effective_against_me;
	int num_of_effective_against_others;
} pokemon_type;

typedef struct pokemon_bio_info {
	double height;
	double weight;
	int attack;
} pokemon_bio_info;

typedef struct Pokemon {
	char *species;
	char *name;
	pokemon_type *type;
	pokemon_bio_info *bio_info;
} pokemon;

/**
 * create an empty pokemon type with default value except name
 * @param name the name of the type
 * @return pointer to the new type
 */
pokemon_type *create_pokemon_type(const char *name);

/**
 * as the name suggests, converts the string to int
 * @param str a string of numbers
 * @return the string converted to type int
 */
int convert_str_to_int(const char *str);

/**
 * create a new object of type pokemon bio info
 * @param height the height of the pokemon
 * @param weight the weight of the pokemon
 * @param attack the attack of the pokemon
 * @return a pointer to a new object of type pokemon_bio_info
 */
pokemon_bio_info *create_pokemon_bio_info(const char *height, const char *weight, const char *attack);

/**
 * create a new object of type pokemon
 * @param name a string containing the name of the pokemon
 * @param species the species of the pokemon
 * @param bio_info the pointer to the bio info of the pokemon
 * @param type a pointer to the type of the pokemon
 * @return if the creation and adding was successful
 */
pokemon *create_pokemon(const char *name, const char *species, pokemon_bio_info *bio_info, pokemon_type *type);

/**
 * add the type to effective against me of type @source
 * @param source the type we want to add to his effective against me
 * @param eff_pok the type we add to the effective against me of type @source
 */
void add_to_effective_against_me(pokemon_type *source, pokemon_type *eff_pok);

/**
 * add the type to effective against others of type @source
 * @param source the type we want to add to his effective against others
 * @param eff_pok the type we add to the effective against others of type @source
 */
void add_to_effective_against_others(pokemon_type *source, pokemon_type *eff_pok);

/**
 * prints the data of the pokemon in the required format
 * @param pok the pointer to the pokemon
 */
void print_pokemon(const pokemon *pok);

/**
 * print the type of the pokemon
 * @param pok_type the type of the pokemon
 */
void print_pokemon_type(const pokemon_type *pok_type);


/**
 * gets the name of the pokemon type
 * @param pok pokemon pointer
 * @return the type name of the pokemon
 */
char *getPokemonTypeName(pokemon *pok);

/**
 * compares the type of 2 pokemons
 * @param pok1 pokemon pointer
 * @param pok2 pokemon pointer
 * @return 1 if the attack of pok1 is bigger, 0 if the atk equals, -1 if the ak of pok1 is smaller
 */
int comparePoksAtks(pokemon *pok1, pokemon *pok2);


/**
 * free all the allocated memory that is tied to the pokemon type
 * @param pok_type the type we want to free the memory of
 */
status free_pokemon_type(pokemon_type *pok_type);

/**
 * frees the memory connected to the pokemon itself
 * @param pok the pointer to a struct of type pokemon
 */
status free_pokemon(pokemon *pok);


#endif //ADVANCED_PROGRAMING_POKEMON_H
