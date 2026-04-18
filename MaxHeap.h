#ifndef ADVANCED_PROGRAMING_MAXHEAP_H
#define ADVANCED_PROGRAMING_MAXHEAP_H

#include "Defs.h"

typedef struct Heap Heap;


/**
 * a function to create a heap
 * @param cmpFunc compare between the elements
 * @param copyFunc gets an element and return a copy of it
 * @param printFunc prints the element
 * @param freeFunc frees the element from the memory
 * @param name the id of the heap
 * @param capacity the maximum number of element inside a heap
 * @return a pointer to the created heap or null if fail
 */
Heap *createHeap(
	equalFunction cmpFunc,
	copyFunction copyFunc,
	printFunction printFunc,
	freeFunction freeFunc,
	char *name, int capacity);

/**
 * deep copies the heap
 * @param oldHeap the heap you want to deep copy
 * @return a copy of @oldHeap or null if fail
 */
Heap *copyHeap(Heap *oldHeap);

/**
 * frees the heap and related elements to it from memory
 * @param heap the heap you want to free from the memory
 * @return is the free was successful or not
 */
status destroyHeap(Heap *heap);

/**
 * insert an element to heap
 * @param heap the heap you want to insert to
 * @param elem the element you want to insert to the heap
 * @return the status of the insertion
 */
status insertToHeap(Heap *heap, element elem);

/**
 * a function to print all the elements inside the heap
 * @param heap the heap you want to print its elements
 * @return the status of the print
 */
status printHeap(Heap *heap);

/**
 * remove the maximum element from the heap and returns a copy of it
 * @param heap the heap you want to remove its maximum element from
 * @return the removed element or null if fail
 */
element PopMaxHeap(Heap *heap);

/**
 * gets a copy of the maximum element from the heap without removing it
 * @param heap the heap you want the maximum element from
 * @return a copy of the maximum element or null if fail
 */
element TopMaxHeap(Heap *heap);

/**
 * gets a copy of the heap id
 * @param heap the heap you want its id
 * @return a copy of the id of @heap or null if fail
 */
char *getHeapId(Heap *heap);

/**
 * gets the number of elements inside the heap
 * @param heap the heap you want the number of elements from
 * @return the number of elements inside @heap or -1 on fail
 */
int getHeapCurrentSize(Heap *heap);


#endif //ADVANCED_PROGRAMING_MAXHEAP_H
