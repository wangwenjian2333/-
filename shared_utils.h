#ifndef SHARED_UTILS_H
#define SHARED_UTILS_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* Bilingual message: prints Chinese text if lang_flag is set, English otherwise */
static inline void bilingual_msg(int lang_flag, const char *zh, const char *en)
{
	printf("%s", lang_flag ? zh : en);
}

/* Generic singly-linked list append macro.
   Appends 'node' to the list defined by 'head'/'tail' pointers.
   The node type must have a 'next' pointer member. */
#define LINKED_LIST_APPEND(head, tail, node) do { \
	(node)->next = NULL;                          \
	if ((head) == NULL) {                         \
		(head) = (node);                          \
		(tail) = (node);                          \
	} else {                                      \
		(tail)->next = (node);                    \
		(tail) = (node);                          \
	}                                             \
} while(0)

/* Generic bubble sort for arrays of fixed-size elements.
   'base'      - pointer to the first element
   'count'     - number of elements
   'elem_size' - sizeof each element
   'cmp'       - comparator returning >0 when a should come after b */
typedef int (*compare_fn)(const void *a, const void *b);

static inline void bubble_sort(void *base, int count, int elem_size, compare_fn cmp)
{
	char *arr = (char *)base;
	char *tmp = (char *)malloc(elem_size);
	int i, j;
	for (i = 0; i < count - 1; i++)
	{
		for (j = 0; j < count - 1 - i; j++)
		{
			if (cmp(arr + j * elem_size, arr + (j + 1) * elem_size) > 0)
			{
				memcpy(tmp, arr + j * elem_size, elem_size);
				memcpy(arr + j * elem_size, arr + (j + 1) * elem_size, elem_size);
				memcpy(arr + (j + 1) * elem_size, tmp, elem_size);
			}
		}
	}
	free(tmp);
}

#endif /* SHARED_UTILS_H */
