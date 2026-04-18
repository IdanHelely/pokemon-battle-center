#ifndef ADVANCED_PROGRAMING_LINKEDLIST_H
#define ADVANCED_PROGRAMING_LINKEDLIST_H

#include "Defs.h"

typedef struct lnkList lnkList;


typedef int (*IsElementByKey)(element, char *);

/**
 * creates the linked list with the function for the elements inside it
 * @param cmpFunc compares between 2 nodes
 * @param copyFunc receives an element and returns the copy of it
 * @param printFunc a function to print the element
 * @param freeFunc frees the element from the memory
 * @param findElementByKey find an element by a string
 * @return a pointer to the new linked list or null if error occurred
 */
lnkList *createLinkedList(
	equalFunction cmpFunc,
	copyFunction copyFunc,
	printFunction printFunc,
	freeFunction freeFunc,
	IsElementByKey findElementByKey);

/**
 * frees the list from the memory, and all its related elements
 * @param newLinkedList a pointer to the linked list you want to free from memory, as well as all the connected elements inside it
 * @return the status of freeing the linked list from memory
 */
status destroyList(lnkList *newLinkedList);

/**
 * appends the node to the end of the linked list
 * @param elem the element you want to insert to the linked list
 * @param linkedList linked list pointer
 * @return the status of insertion
 */
status appendNode(element elem, lnkList *linkedList);

/**
 * removes the node from the linked list and memory
 * @param elem the element you want to remove from the linked list
 * @param linkedList linked list pointer
 * @return the deletion status
 */
status deleteNode(element elem, lnkList *linkedList);

/**
 * print the list by order
 * @param linkedList linked list pointer
 * @return the display status
 */
status displayList(lnkList *linkedList);

/**
 * search a node by a key id
 * @param linkedList linked list pointer
 * @param key the key of the node value
 * @return the node value found with the key of @key
 */
element searchByKeyInList(lnkList *linkedList, char *key);


#endif //ADVANCED_PROGRAMING_LINKEDLIST_H
