#include "MaxHeap.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Heap {
	int size;
	int capacity;
	char *name;
	equalFunction cmpFunc;
	copyFunction copyFunc;
	printFunction printFunc;
	freeFunction freeFunc;
	element *heapList;
};

Heap *createHeap(equalFunction cmpFunc, copyFunction copyFunc, printFunction printFunc, freeFunction freeFunc,
                 char *name,
                 int capacity) {
	if (!cmpFunc || !copyFunc || !printFunc || !freeFunc) return NULL;
	Heap *newHeap = (Heap *) malloc(sizeof(Heap));
	if (!newHeap) return NULL;
	element *heapList = (element *) malloc(sizeof(element) * capacity);
	if (!heapList) {
		free(newHeap);
		return NULL;
	};
	newHeap->cmpFunc = cmpFunc;
	newHeap->copyFunc = copyFunc;
	newHeap->printFunc = printFunc;
	newHeap->freeFunc = freeFunc;
	newHeap->capacity = capacity;
	newHeap->size = 0;
	newHeap->name = name;
	newHeap->heapList = heapList;

	return newHeap;
}

Heap *copyHeap(Heap *oldHeap) {
	if (!oldHeap) return NULL;
	Heap *newHeap = (Heap *) malloc(sizeof(Heap));
	if (!newHeap) return NULL;
	element *heapList = (element *) malloc(sizeof(element) * oldHeap->capacity);
	if (!heapList) {
		free(newHeap);
		return NULL;
	};
	char *newName = strdup(oldHeap->name);
	if (!newName) {
		free(newHeap);
		free(heapList);
		return NULL;
	}
	newHeap->cmpFunc = oldHeap->cmpFunc;
	newHeap->copyFunc = oldHeap->copyFunc;
	newHeap->printFunc = oldHeap->printFunc;
	newHeap->freeFunc = oldHeap->freeFunc;
	newHeap->capacity = oldHeap->capacity;
	newHeap->name = newName;
	newHeap->size = oldHeap->size;
	newHeap->heapList = heapList;

	for (int i = 0; i < newHeap->size; ++i) newHeap->heapList[i] = oldHeap->copyFunc(oldHeap->heapList[i]);

	return newHeap;
}

status destroyHeap(Heap *heap) {
	if (!heap) return variableFailure;
	for (int i = 0; i < heap->size; ++i) heap->freeFunc(heap->heapList[i]);
	free(heap->heapList);
	free(heap->name);
	free(heap);
	return success;
}

/**
 * a recursive local function to balance the heap
 * @param heap the heap you want to balance
 * @param index what index you want the balance to start from
 */
static void maxHeapifyDown(Heap *heap, int index) {
	int largest = index;
	if (!heap) return;
	int left = 2 * index + 1;
	int right = 2 * index + 2;
	if (left < heap->size && heap->cmpFunc(heap->heapList[left], heap->heapList[largest]) == 1) largest = left;
	if (right < heap->size && heap->cmpFunc(heap->heapList[right], heap->heapList[largest]) == 1) largest = right;
	if (largest != index) {
		element temp = heap->heapList[largest];
		heap->heapList[largest] = heap->heapList[index];
		heap->heapList[index] = temp;
		maxHeapifyDown(heap, largest);
	}
}

static void heapifyUp(Heap *heap, int index) {
	while (index > 0) {
		int parent = (index - 1) / 2;

		if (heap->cmpFunc(heap->heapList[index], heap->heapList[parent]) <= 0) break;
		element temp = heap->heapList[index];
		heap->heapList[index] = heap->heapList[parent];
		heap->heapList[parent] = temp;
		index = parent;
	}
}

status insertToHeap(Heap *heap, element elem) {
	if (!heap || !elem) return variableFailure;
	if (heap->size == heap->capacity) return fullCapacity;
	heap->size++;
	heap->heapList[heap->size - 1] = elem;
	heapifyUp(heap, heap->size - 1);
	// for (int i = (heap->size / 2) - 1; i >= 0; i--) heapifyUp(heap, i);
	// balance the rest of the heap
	return success;
}

status printHeap(Heap *heap) {
	if (!heap) return variableFailure;
	printf("%s:\n", heap->name);
	if (heap->size == 0) {
		printf("No elements.\n\n");
		return emptyElement;
	}
	Heap *tempHeap = copyHeap(heap);
	if (!tempHeap) return logicFailure;
	for (int i = 0; i < heap->size; ++i) {
		element curr = PopMaxHeap(tempHeap);
		if (!curr) return logicFailure;

		printf("%d. ", i + 1);
		heap->printFunc(curr);
		heap->freeFunc(curr);
	}
	destroyHeap(tempHeap);
	return success;
}

element PopMaxHeap(Heap *heap) {
	if (!heap) return NULL;
	element curr = heap->heapList[0];
	heap->heapList[0] = heap->heapList[heap->size - 1];
	heap->heapList[heap->size - 1] = NULL;
	heap->size--;
	if (heap->size > 1) maxHeapifyDown(heap, 0);
	return curr;
}

element TopMaxHeap(Heap *heap) {
	if (!heap || heap->size == 0) return NULL;
	return heap->copyFunc(heap->heapList[0]);
}

char *getHeapId(Heap *heap) {
	if (!heap) return NULL;
	char *nameCpy = (char *) malloc(strlen(heap->name) + 1);
	if (!nameCpy) return NULL;
	strcpy(nameCpy, heap->name);
	return nameCpy;
}

int getHeapCurrentSize(Heap *heap) {
	if (!heap) return -1;
	return heap->size;
}
