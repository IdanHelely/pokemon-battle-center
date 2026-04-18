#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Pokemon.h"

pokemon_type *create_pokemon_type(const char *name) {
	if (!name) return NULL;
	pokemon_type *type = malloc(sizeof(pokemon_type));
	if (type == NULL) return NULL;
	// if the malloc creation was not successful

	type->name = malloc(strlen(name) + 1);
	if (!type->name) return NULL;
	// if the malloc creation was not successful

	strcpy(type->name, name);
	type->num_of_effective_against_me = 0;
	type->num_of_effective_against_others = 0;
	type->num_of_pokemons = 0;
	type->effective_against_me = NULL;
	type->effective_against_others = NULL;

	return type;
}

double convert_str_to_double(const char *str) {
	char *end;
	const double result = strtod(str, &end);
	if (*end == *str) return -1;
	return result;
}

int convert_str_to_int(const char *str) {
	char *end;
	const long result = strtol(str, &end, 10);
	if (*end == *str) return -1;
	return (int) result;
}


pokemon_bio_info *create_pokemon_bio_info(const char *height, const char *weight, const char *attack) {
	if (!height || !weight || !attack) return NULL;
	// if the params are not right
	pokemon_bio_info *bio_info = (pokemon_bio_info *) malloc(sizeof(pokemon_bio_info));
	if (bio_info == NULL)return NULL;
	// if the convertion was not successful

	double new_var = convert_str_to_double(height);
	if (new_var == -1) {
		// if the convertion was not successful
		free(bio_info);
		return NULL;
	};
	bio_info->height = new_var;

	new_var = convert_str_to_double(weight);
	if (new_var == -1) {
		// if the convertion was not successful
		free(bio_info);
		return NULL;
	};
	bio_info->weight = new_var;

	const int new_atk = convert_str_to_int(attack);
	if (new_atk == -1) {
		// if the convertion was not successful
		free(bio_info);
		return NULL;
	};
	bio_info->attack = new_atk;


	return bio_info;
}

pokemon *create_pokemon(const char *name, const char *species, pokemon_bio_info *bio_info, pokemon_type *type) {
	if (!name || !species || !bio_info || !type) return NULL;
	// if the params are wrong or null
	pokemon *new_pokemon = (pokemon *) malloc(sizeof(pokemon));

	if (new_pokemon == NULL) return NULL;
	// if the malloc creation went wrong

	new_pokemon->name = strdup(name);
	new_pokemon->species = strdup(species);
	if (!new_pokemon->name || !new_pokemon->species) {
		// if the deep copy of the strings went wrong
		if (new_pokemon->name) free(new_pokemon->name);
		if (new_pokemon->species) free(new_pokemon->species);
		free(new_pokemon);
		return NULL;
	}

	new_pokemon->type = type;
	new_pokemon->bio_info = bio_info;
	// type->num_of_pokemons++;

	return new_pokemon;
}


pokemon_type **realloc_pok_list(pokemon_type **lst, const int num) {
	pokemon_type **new_add = realloc(lst, num * sizeof(pokemon_type *));
	if (new_add == NULL) return NULL;
	// if the reallocation went wrong

	return new_add;
}

void add_to_effective_against_me(pokemon_type *source, pokemon_type *eff_pok) {
	source->num_of_effective_against_me++;
	source->effective_against_me = realloc_pok_list(source->effective_against_me, source->num_of_effective_against_me);
	source->effective_against_me[source->num_of_effective_against_me - 1] = eff_pok;
}

void add_to_effective_against_others(pokemon_type *source, pokemon_type *eff_pok) {
	source->num_of_effective_against_others++;
	source->effective_against_others = realloc_pok_list(source->effective_against_others,
	                                                    source->num_of_effective_against_others);
	source->effective_against_others[source->num_of_effective_against_others - 1] = eff_pok;
}


pokemon_type **del_eff_against(pokemon_type **eff_against, int *num_of_eff, const char *del_target) {
	if (!eff_against || !del_target || *num_of_eff == 0) return eff_against;
	// if one of the params are null

	for (int i = 0; i < *num_of_eff; i++) {
		if (strcmp(eff_against[i]->name, del_target) == 0) {
			if (*num_of_eff == 1) {
				// if the list contains only the deletion target
				free(eff_against);
				*num_of_eff = 0;
				return NULL;
			}
			for (int j = i; j < *num_of_eff - 1; j++) eff_against[j] = eff_against[j + 1];
			// move all the elements one left, starting from the target to delete
			(*num_of_eff)--;
			// downsize the number of elements

			pokemon_type **new_list = realloc_pok_list(eff_against, *num_of_eff);
			// resize the array
			if (new_list != NULL) eff_against = new_list;
			break;
		}
	}
	return eff_against;
}

enum e_status del_from_effective_against_me(pokemon_type *source, const char *del_target) {
	if (!source || !del_target) return variableFailure;

	const int old_count = source->num_of_effective_against_me;
	// saves the old count to compare after deletion
	source->effective_against_me = del_eff_against(source->effective_against_me, &source->num_of_effective_against_me,
	                                               del_target);

	if (source->num_of_effective_against_me == old_count) return logicFailure;
	// if the number of elements is identical
	return success;
}

enum e_status del_from_effective_against_others(pokemon_type *source, const char *del_target) {
	if (!source || !del_target) return variableFailure;
	const int old_count = source->num_of_effective_against_others;
	source->effective_against_others = del_eff_against(source->effective_against_others,
	                                                   &source->num_of_effective_against_others, del_target);

	if (source->num_of_effective_against_others == old_count) return logicFailure;
	return success;
}


void print_pokemon(const pokemon *pok) {
	printf("%s :\n%s, %s Type.\nHeight: %.2f m    Weight: %.2f kg    Attack: %d\n\n",
	       pok->name, pok->species, pok->type->name, pok->bio_info->height, pok->bio_info->weight,
	       pok->bio_info->attack);
}

void print_eff_against_poks(pokemon_type **eff_lst, const int size) {
	for (int i = 0; i < size; ++i) {
		printf("%s%s", eff_lst[i]->name, i == size - 1 ? "" : " ,");
		// sort of concats the type names in the effective against
	};
}

void print_pokemon_type(const pokemon_type *pok_type) {
	char *type_name = pok_type->name;
	printf("Type %s -- %d pokemons", type_name, pok_type->num_of_pokemons);

	if (pok_type->num_of_effective_against_me > 0) {
		printf("\n\tThese types are super-effective against %s:", type_name);
		print_eff_against_poks(pok_type->effective_against_me, pok_type->num_of_effective_against_me);
	}

	if (pok_type->num_of_effective_against_others > 0) {
		printf("\n\t%s moves are super-effective against:", type_name);
		print_eff_against_poks(pok_type->effective_against_others, pok_type->num_of_effective_against_others);
	}

	printf("\n\n");
}

char *getPokemonTypeName(pokemon *pok) {
	if (!pok) return NULL;
	return pok->type->name;
}

int comparePoksAtks(pokemon *pok1, pokemon *pok2) {
	int firstAttack = pok1->bio_info->attack;
	int secondAttack = pok2->bio_info->attack;

	if (firstAttack > secondAttack) return 1;
	if (firstAttack == secondAttack) return 0;
	return -1;
}

status free_pokemon_type(pokemon_type *pok_type) {
	if (!pok_type) return variableFailure;
	free(pok_type->name);
	free(pok_type->effective_against_me);
	free(pok_type->effective_against_others);
	free(pok_type);
	return success;
}

status free_pokemon(pokemon *pok) {
	if (!pok) return variableFailure;
	free(pok->name);
	free(pok->species);
	free(pok->bio_info);
	free(pok);
	return success;
}
