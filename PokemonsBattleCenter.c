#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "BattleByCategory.h"
#include "Pokemon.h"

static Battle battles;
static pokemon_type **pokemonTypes;

// creates a pokemon when
pokemon *createNewPokemonFromData(char *pokemon_name, char *spc, char *height, char *weight, char *atk,
                                  pokemon_type *pokType) {
	pokemon_bio_info *bio = create_pokemon_bio_info(height, weight, atk);
	// create the pokemon bio and find the type of the pokemon
	if (!bio || !pokType) return NULL;
	pokemon *newPokemon = create_pokemon(pokemon_name, spc, bio, pokType);
	if (!newPokemon) return NULL;
	// in case of creation failure return fail
	return newPokemon;
}

// insert a pokemon to the battles struct
status insertNewPokemonHelper(pokemon *pok, int capacity) {
	if (!pok) return variableFailure;
	if (pok->type->num_of_pokemons >= capacity) {
		// printf("%s\n", pok->type->name);
		free_pokemon(pok);
		printf("Type at full capacity.\n");
		return fullCapacity;
	}
	status insertStatus = insertObject(battles, pok);
	if (insertStatus == success) pok->type->num_of_pokemons++;
	return insertStatus;
}

// frees all the pokemon types
void freeAllTypes(const int num_of_types) {
	for (int i = 0; i < num_of_types; ++i) {
		free_pokemon_type(pokemonTypes[i]);
	}
	free(pokemonTypes);
}

// is the pokemon (pok1) effected for worse by pok2
bool isEffected(pokemon *pok1, pokemon *pok2) {
	for (int i = 0; i < pok1->type->num_of_effective_against_me; ++i) {
		if (strcmp(pok1->type->effective_against_me[i]->name, pok2->type->name) == 0) return true;
	}
	for (int i = 0; i < pok2->type->num_of_effective_against_others; ++i) {
		if (strcmp(pok2->type->effective_against_others[i]->name, pok1->type->name) == 0) return true;
	}

	return false;
}

// gets the attack according to the second pokemon
int getAttack(element firstElem, element secondElem, int *attackFirst, int *attackSecond) {
	pokemon *convFirstElem = (pokemon *) firstElem;
	pokemon *convSecondElem = (pokemon *) secondElem;
	*attackFirst = convFirstElem->bio_info->attack;
	*attackSecond = convSecondElem->bio_info->attack;

	if (isEffected(convFirstElem, convSecondElem) == true) *attackFirst = (*attackFirst < 10) ? 0 : *attackFirst - 10;
	if (isEffected(convSecondElem, convFirstElem) == true)
		*attackSecond = (*attackSecond < 10) ? 0 : *attackSecond - 10;


	return *attackFirst - *attackSecond;
}

// compares the attack of 2 pokemons
int comparePoks(element pok1, element pok2) {
	return comparePoksAtks(pok1, pok2);
}

// creates a deep copy from the pokemon
element copyPok(element pok) {
	if (!pok) return NULL;
	pokemon *conv_pok = (pokemon *) pok;
	char height[300];
	char weight[300];
	char atk[300];

	sprintf(height, "%f", conv_pok->bio_info->height);
	sprintf(weight, "%f", conv_pok->bio_info->weight);
	sprintf(atk, "%d", conv_pok->bio_info->attack);

	return createNewPokemonFromData(conv_pok->name, conv_pok->species, height, weight, atk, conv_pok->type);
}

// get category wrapper
char *getCategoryHelper(element elem) {
	pokemon *convElem = (pokemon *) elem;
	if (!convElem) return NULL;
	return getPokemonTypeName(convElem);
}

// free element wrapper
status freeElementHelper(element elem) {
	if (!elem) return variableFailure;
	return free_pokemon((pokemon *) elem);
}

// print element wrapper
status printElementHelper(element elem) {
	if (!elem) return variableFailure;
	print_pokemon((pokemon *) elem);
	return success;
}


// a function to find the pokemon type in the types of pokemons (the list/malloc)
pokemon_type *find_pok_type(const char *pok_type, const int number_of_types) {
	// if the pokemon types is not initialized
	if (!pokemonTypes) return NULL;

	for (int i = 0; i < number_of_types; ++i) {
		// if found return the pokemon
		if (strcmp(pokemonTypes[i]->name, pok_type) == 0) return pokemonTypes[i];
	}
	// if not found
	return NULL;
}

// initialize the types list
void initTypes(int number_of_types) {
	pokemonTypes = malloc(sizeof(pokemon_type *) * number_of_types);
}

// reads from the file and inserts the data to the correct places
status init_file_read(const int number_of_types, const int capacityInType, FILE *fptr) {
	if (!number_of_types || !capacityInType || !fptr) return variableFailure;
	// initialize the pokemon types and the pokemons
	initTypes(number_of_types);
	if (!pokemonTypes) return allocationFailure;


	char buffer[300];
	int L_lvl = 0;
	// indicator for the location we are in the file:
	// 0- have yet created pok types
	// 1- start creating pok types
	// 2- created the types and start add effectiveness
	// 3- create pokemons
	// number of created pokemons


	// go over all the lines in the file
	while (fgets(buffer, 300, fptr)) {
		buffer[strcspn(buffer, "\n\r")] = 0;

		if (L_lvl == 1) {
			char *categoriesStr = malloc(strlen(buffer) + 1);
			if (!categoriesStr) return allocationFailure;
			strcpy(categoriesStr, buffer);

			battles = createBattleByCategory(capacityInType, number_of_types, categoriesStr, comparePoks, copyPok,
			                                 freeElementHelper, getCategoryHelper, getAttack, printElementHelper);
			free(categoriesStr);

			// start creating the pokemon types
			char *types = strtok(buffer, ",");
			// divide the types by ","
			int addedTypes = 0;
			while (types != NULL) {
				// go over each type
				pokemon_type *newPokType = create_pokemon_type(types);
				// create the type and add it to the pokemon types
				if (!newPokType) return logicFailure;
				pokemonTypes[addedTypes] = newPokType;
				addedTypes++;
				types = strtok(NULL, ",");
			}

			L_lvl = 2;
			// after the type creation comes the adding to effective against
		} else if (L_lvl == 2) {
			const char *eff_against = strstr(buffer, "effective-against-");
			// search for the sub_string "effective-against-"
			if (eff_against != NULL) {
				char buffer_copy[300];
				strcpy(buffer_copy, buffer);
				// copy the buffer

				const char *type = strtok(buffer_copy, " ");
				// extract the type from the line to add to his effective-against
				pokemon_type *pokType = find_pok_type(++type, number_of_types);
				if (!pokType) return notFound;


				char *effective_types = strstr(buffer, ":");
				effective_types = strtok(++effective_types, ",");
				// extract the types that are effective-against

				const int is_eff_me = strstr(buffer, "effective-against-me") != NULL ? 1 : 0;
				// check where to add the types, effective-against-me or effective-against-others

				while (effective_types != NULL) {
					// add each type to the effective-against
					pokemon_type *eff_pok_type = find_pok_type(effective_types, number_of_types);

					if (is_eff_me) add_to_effective_against_me(pokType, eff_pok_type);
					else add_to_effective_against_others(pokType, eff_pok_type);

					effective_types = strtok(NULL, ",");
				}
			}
		} else if (L_lvl == 3) {
			// start the creation of the pokemons
			char *pokemon_data = strtok(buffer, ",");
			// divide the data by "," and for each of the data create a variable

			char *pokemon_name = pokemon_data;
			pokemon_data = strtok(NULL, ",");
			char *spc = pokemon_data;

			pokemon_data = strtok(NULL, ",");
			char *height = pokemon_data;
			pokemon_data = strtok(NULL, ",");
			char *weight = pokemon_data;
			pokemon_data = strtok(NULL, ",");
			char *atk = pokemon_data;

			pokemon_data = strtok(NULL, ",");
			char *type_name = pokemon_data;
			pokemon_type *pokType = find_pok_type(type_name, number_of_types);

			pokemon *newPok = createNewPokemonFromData(pokemon_name, spc, height, weight, atk, pokType);
			if (!newPok) return logicFailure;
			status insertionStatus = insertNewPokemonHelper(newPok, capacityInType);
			if (insertionStatus != success) {
				free_pokemon(newPok);
				return insertionStatus;
			}
		}


		if (strncmp(buffer, "Types", 5) == 0) L_lvl = 1;
		// if found the word types start type creation
		if (strncmp(buffer, "Pokemons", 8) == 0) L_lvl = 3;
		// if found the word pokemons start pokemon creation
	}

	fclose(fptr);
	// close the connection to the file
	return success;
}

static void printMenu() {
	printf(
		"Please choose one of the following numbers:\n"
		"1 : Print all Pokemons by types\n"
		"2 : Print all Pokemons types\n"
		"3 : Insert Pokemon to battles training camp\n"
		"4 : Remove strongest Pokemon by type\n"
		"5 : Fight\n"
		"6 : Exit\n"
	);
}

// print all the pokemon types
void printAllPokemonsTypes(const int num_of_types) {
	// if the types are null, there is a memory problem
	if (!pokemonTypes) return;

	for (int i = 0; i < num_of_types; ++i) {
		print_pokemon_type(pokemonTypes[i]);
	}
}


// gets pokemon data from user and creates a new pokemon according to it
pokemon *handleInsertFromUser(int numOfTypes, int capacity, int isForInsert) {
	char *prtstrPok = "Please enter Pokemon";
	printf("%s type name:\n", prtstrPok);
	char pokTypeInput[300];
	scanf(" %s", pokTypeInput);
	pokemon_type *pokType = find_pok_type(pokTypeInput, numOfTypes);
	if (!pokType) {
		printf("Type name doesn't exist.\n");
		return NULL;
	}
	if (pokType->num_of_pokemons >= capacity && isForInsert) {
		printf("Type at full capacity.\n");
		return NULL;
	}
	printf("%s name:\n", prtstrPok);
	char pokName[300];
	scanf(" %s", pokName);
	printf("%s species:\n", prtstrPok);
	char pokSpc[300];
	scanf(" %s", pokSpc);
	printf("%s height:\n", prtstrPok);
	char height[300];
	scanf(" %s", height);
	printf("%s weight:\n", prtstrPok);
	char weight[300];
	scanf(" %s", weight);
	printf("%s attack:\n", prtstrPok);
	char atk[300];
	scanf(" %s", atk);

	return createNewPokemonFromData(pokName, pokSpc, height, weight, atk, pokType);
}

// removes the max attack pokemon from the battle struct according to type
status handleRemoveMax(int numOfTypes) {
	printf("Please enter type name:\n");
	char pokTypeInput[300];
	scanf(" %s", pokTypeInput);
	pokemon_type *pokType = find_pok_type(pokTypeInput, numOfTypes);
	if (!pokType) {
		printf("Type name doesn't exist.\n");
		return notFound;
	}
	if (pokType->num_of_pokemons == 0) {
		printf("There is no Pokemon to remove.\n");
		return emptyElement;
	}
	pokemon *maxPok = removeMaxByCategory(battles, pokType->name);
	if (!maxPok) return logicFailure;
	pokType->num_of_pokemons--;
	printf("The strongest Pokemon was removed:\n");
	print_pokemon(maxPok);
	free_pokemon(maxPok);
	return success;
}

// handle the fight functionallity
status handleFight(int numOfTypes, int capacity) {
	pokemon *userPokemon = handleInsertFromUser(numOfTypes, capacity, 0);
	if (!userPokemon) return nonExistentElement;
	printf("You choose to fight with:\n");
	print_pokemon(userPokemon);
	pokemon *winner = fight(battles, userPokemon);

	if (!winner) {
		printf("There are no Pokemons to fight against you.\n");
	}

	if (winner != userPokemon) free_pokemon(winner);

	free_pokemon(userPokemon);
	return success;
}

// in case of memory failure or logical failure(cases that should not happen🙃)
void handleMemoryError(int numberOfTypes) {
	if (pokemonTypes) freeAllTypes(numberOfTypes);
	if (battles) {
		destroyBattleByCategory(battles);
		battles = NULL;
	}
	printf("No memory available.\n");
}


int main(int args_num, char *args[]) {
	const int number_of_types = (int) strtol(args[1], NULL, 10);
	// total number of types
	const int capacityInType = (int) strtol(args[2], NULL, 10);
	// total number of pokemons
	const char *file_path = args[3];

	// open the file in reading mode, using the file path
	FILE *fptr = fopen(file_path, "r");
	status file_status = init_file_read(number_of_types, capacityInType, fptr);
	if (file_status != success) {
		handleMemoryError(number_of_types);
		fclose(fptr);
		return 1;
	}
	status funcStatus = success;

	while (1) {
		printMenu();
		char user_i[300];
		scanf(" %s", user_i);

		if (strlen(user_i) != 1) {
			// if the input is more then 1 character
			printf("Please choose a valid number.\n");
			continue;
		}
		const int userChoice = convert_str_to_int(user_i);

		switch (userChoice) {
			case 1:
				displayObjectsByCategories(battles);
				break;
			case 2:
				printAllPokemonsTypes(number_of_types);
				break;
			case 3: {
				pokemon *newPok = handleInsertFromUser(number_of_types, capacityInType, 1);
				if (newPok) {
					funcStatus = insertNewPokemonHelper(newPok, capacityInType);
					if (funcStatus == success) {
						printf("The Pokemon was successfully added.\n");
						print_pokemon(newPok);
					}
				}
				break;
			}
			case 4:
				funcStatus = handleRemoveMax(number_of_types);
				break;
			case 5:
				funcStatus = handleFight(number_of_types, capacityInType);
				break;
			case 6:
				destroyBattleByCategory(battles);
				freeAllTypes(number_of_types);
				printf("All the memory cleaned and the program is safely closed.\n ");
				return 0;
			default:
				printf("Please choose a valid number.\n");
				break;
		}
		// in case of fatal failiure aka memory fail
		if (funcStatus == logicFailure || funcStatus == allocationFailure) {
			handleMemoryError(number_of_types);
			return 1;
		}
	}
}
