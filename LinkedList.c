#include "LinkedList.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>



typedef struct Node {
	element value;
	struct Node *next;
	struct Node *prev;
} Node;

struct lnkList {
	Node *head;
	Node *tail;
	int size;
	equalFunction cmpFunc;
	copyFunction copyFunc;
	printFunction printFunc;
	freeFunction freeFunc;
	IsElementByKey isElementByKey;
};



lnkList *createLinkedList(const equalFunction cmpFunc, const copyFunction copyFunc, const printFunction printFunc,
                          const freeFunction freeFunc, IsElementByKey findElementByKey) {
	if (!cmpFunc || !copyFunc || !printFunc || !freeFunc) return NULL;
	lnkList *newLinkedList = (lnkList *) malloc(sizeof(lnkList));
	if (!newLinkedList) return NULL;
	newLinkedList->cmpFunc = cmpFunc;
	newLinkedList->copyFunc = copyFunc;
	newLinkedList->printFunc = printFunc;
	newLinkedList->freeFunc = freeFunc;
	newLinkedList->isElementByKey = findElementByKey;
	newLinkedList->size = 0;
	newLinkedList->head = NULL;
	newLinkedList->tail = NULL;
	return newLinkedList;
}

status destroyList(lnkList *newLinkedList) {
	if (!newLinkedList) return variableFailure;
	Node *currentNode = newLinkedList->head;
	while (currentNode) {
		newLinkedList->freeFunc(currentNode->value);
		Node *delPointer = currentNode;
		currentNode = currentNode->next;
		free(delPointer);
	}
	free(newLinkedList);
	return success;
}

status appendNode(element elem, lnkList *linkedList) {
	if (!linkedList || !elem) return variableFailure;
	Node *newNode = (Node *) malloc(sizeof(Node));
	if (!newNode) return allocationFailure;
	newNode->value = linkedList->copyFunc(elem);
	newNode->next = NULL;

	if (linkedList->size > 0) linkedList->tail->next = newNode;
	else linkedList->head = newNode;
	linkedList->tail = newNode;

	linkedList->size++;
	return success;
}


status deleteNode(element elem, lnkList *linkedList) {
	if (!elem || !linkedList) return variableFailure;
	Node *currentNode = linkedList->head;
	while (currentNode) {
		if (linkedList->cmpFunc(elem, currentNode->value)) {
			if (!currentNode->next && !currentNode->prev) {
				// if the element is the only element in the list
				linkedList->head = NULL;
				linkedList->tail = NULL;
			} else if (!currentNode->prev) {
				// if the node is the head
				currentNode->next->prev = NULL;
				linkedList->head = currentNode->next;
			} else if (!currentNode->next) {
				// if the node is the tail
				currentNode->prev->next = NULL;
				linkedList->tail = currentNode->prev;
			} else {
				// if the node has prev and next(in the middle)
				currentNode->prev->next = currentNode->next;
				currentNode->next->prev = currentNode->prev;
			}

			linkedList->freeFunc(currentNode->value);
			free(currentNode);
			return success;
		}
		currentNode = currentNode->next;
	}
	return notFound;
}


status displayList(lnkList *linkedList) {
	if (!linkedList) return variableFailure;
	const Node *currentNode = linkedList->head;

	while (currentNode) {
		linkedList->printFunc(currentNode->value);
		currentNode = currentNode->next;
	}
	return success;
}

element searchByKeyInList(lnkList *linkedList, char *key) {
	if (!linkedList || !key) return NULL;
	const Node *currentNode = linkedList->head;
	while (currentNode) {
		if (linkedList->isElementByKey(currentNode->value, key)) return currentNode->value;
		currentNode = currentNode->next;
	}
	return NULL;
}
