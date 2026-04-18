#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "BattleByCategory.h"
#include "LinkedList.h"
#include "MaxHeap.h"

struct battle_s {
	lnkList *battle;
	equalFunction equalElement;
	copyFunction copyElement;
	freeFunction freeElement;
	getCategoryFunction getCategory;
	getAttackFunction getAttack;
	printFunction printElement;
	char *categoriesStr;
	int numberOfCategories;
};

// function that compares 2 heaps
int compareHeaps(void *a, void *b) {
	if (!a || !b) return 0;
	char *aId = getHeapId((Heap *) a);
	char *bId = getHeapId((Heap *) b);
	if (!aId || !bId) return 0;
	int isEqual = strcmp(aId, bId) == 0;
	free(aId);
	free(bId);
	return isEqual;
}

// a wrapper function to copy the heap
element copyHeapWrapper(element oldHeap) {
	if (!oldHeap) return NULL;
	Heap *newHeap = copyHeap((Heap *) oldHeap);
	return (element) newHeap;
}

// a wrapper function to print the heap
status printHeapWrapper(void *heap) {
	return printHeap((Heap *) heap);
}

// a wrapper to free the heap from the disk
status destroyHeapWrapper(element heap) {
	return destroyHeap((Heap *) heap);
}

// wrapper function to compare a heap id to id
int equalElementWrapper(element a, char *b) {
	if (!a || !b) return 0;
	char *aId = getHeapId((Heap *) a);
	if (!aId) return 0;
	int isEqual = strcmp(aId, b) == 0;
	free(aId);
	return isEqual;
}

Battle createBattleByCategory(int capacity, int numberOfCategories, char *categories, equalFunction equalElement,
                              copyFunction copyElement, freeFunction freeElement, getCategoryFunction getCategory,
                              getAttackFunction getAttack, printFunction printElement) {
	if (!equalElement || !copyElement || !freeElement || !getCategory || !getAttack || !printElement) return NULL;
	Battle battle_data = malloc(sizeof(struct battle_s));
	if (!battle_data) return NULL;

	lnkList *battle = createLinkedList(compareHeaps, copyHeapWrapper, printHeapWrapper, destroyHeapWrapper,
	                                   equalElementWrapper);

	if (!battle) {
		free(battle_data);
		return NULL;
	}

	char *categoriesStr = strdup(categories);
	if (!categoriesStr) {
		destroyList(battle);
		free(battle_data);
		return NULL;
	}

	char *currCategory = strtok(categories, ",");
	while (currCategory) {
		char *newCategory = strdup(currCategory);
		if (!newCategory) {
			free(categoriesStr);
			destroyBattleByCategory(battle_data);
			return NULL;
		}
		Heap *category = createHeap(equalElement, copyElement, printElement, freeElement, newCategory,
		                            capacity);

		if (!category) {
			free(categoriesStr);
			destroyBattleByCategory(battle_data);
			return NULL;
		}
		appendNode(category, battle);
		destroyHeap(category);
		currCategory = strtok(NULL, ",");
	}

	battle_data->battle = battle;
	battle_data->equalElement = equalElement;
	battle_data->copyElement = copyElement;
	battle_data->freeElement = freeElement;
	battle_data->getCategory = getCategory;
	battle_data->getAttack = getAttack;
	battle_data->categoriesStr = categoriesStr;
	battle_data->numberOfCategories = numberOfCategories;
	battle_data->printElement = printElement;

	return battle_data;
}


status destroyBattleByCategory(Battle b) {
	if (!b) return variableFailure;
	destroyList(b->battle);
	free(b->categoriesStr);
	free(b);
	return success;
}

status insertObject(Battle b, element elem) {
	if (!b || !elem) return variableFailure;
	Heap *heap = searchByKeyInList(b->battle, (element) b->getCategory(elem));
	if (!heap) return nonExistentElement;
	insertToHeap(heap, elem);
	return success;
}


void displayObjectsByCategories(Battle b) {
	if (!b) return;
	displayList(b->battle);
}

element removeMaxByCategory(Battle b, char *category) {
	if (!b || !category) return NULL;
	Heap *categoryHeap = searchByKeyInList(b->battle, (void *) category);
	if (!categoryHeap) return NULL;
	return PopMaxHeap(categoryHeap);
}

int getNumberOfObjectsInCategory(Battle b, char *category) {
	if (!b || !category) return 0;
	Heap *categoryHeap = searchByKeyInList(b->battle, (void *) category);
	if (!categoryHeap) return 0;
	return getHeapCurrentSize(categoryHeap);
}

element fight(Battle b, element elem) {
	if (!b || !elem) return NULL;
	char *categoriesCopy = strdup(b->categoriesStr);
	if (!categoriesCopy) return NULL;
	// strcpy(categoriesCopy, b->categoriesStr);
	char *category = strtok(categoriesCopy, ",");

	element chosen = NULL;
	int chosenAtk = -1;
	int elemAtk = -1;
	while (category) {
		int firstAttack = -1;
		Heap *currHeap = searchByKeyInList(b->battle, (void *) category);
		if (!currHeap) {
			category = strtok(NULL, ",");
			continue;
		}
		element currElem = TopMaxHeap(currHeap);
		if (!currElem) {
			category = strtok(NULL, ",");
			continue;
		}

		b->getAttack(currElem, elem, &firstAttack, &elemAtk);
		if (firstAttack < 0) {
			category = strtok(NULL, ",");
			continue;
		}
		if (!chosen || firstAttack > chosenAtk) {
			b->freeElement(chosen);
			chosen = currElem;
			chosenAtk = firstAttack;
		} else b->freeElement(currElem);

		category = strtok(NULL, ",");
	}
	free(categoriesCopy);
	if (!chosen || chosenAtk < 0 || elemAtk < 0) return NULL;
	int outcome = b->getAttack(chosen, elem, &chosenAtk, &elemAtk);
	printf("The final battle between:\n");
	b->printElement(elem);
	printf("In this battle his attack is :%d\n\n"
	       "against ", elemAtk);
	b->printElement(chosen);
	printf("In this battle his attack is :%d\n\n", chosenAtk);
	if (outcome == 0) {
		printf("IT IS A DRAW.\n");
		return chosen;
	}
	printf("THE WINNER IS:\n");
	if (outcome < 0) {
		b->printElement(elem);
		b->freeElement(chosen);
		return elem;
	}
	b->printElement(chosen);
	return chosen;
}
