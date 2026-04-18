#ifndef ADVANCED_PROGRAMING_DEFS_H
#define ADVANCED_PROGRAMING_DEFS_H

typedef enum e_bool { false, true } bool;

typedef enum e_status {
	success,
	allocationFailure,
	logicFailure,
	nonExistentElement,
	notFound,
	variableFailure,
	emptyElement,
	fullCapacity,
} status;

typedef struct battle_s *Battle;

typedef void *element;

typedef element (*copyFunction)(element);

typedef status (*freeFunction)(element);

typedef status (*printFunction)(element);

typedef int (*equalFunction)(element, element);

typedef char *(*getCategoryFunction)(element);

typedef int (*getAttackFunction)(element firstElem, element secondElem, int *attackFirst, int *attackSecond);

#endif //ADVANCED_PROGRAMING_DEFS_H
