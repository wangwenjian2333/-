#ifndef MEDAL_H
#define MEDAL_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    char nation[100];
    int goldNumber;
    int silverNumber;
    int bronzeNumber;
    int sum;
} Medal;

/* Sort an array of Medal entries by total medal count (ascending).
   Uses bubble sort matching the original algorithm. */
void medal_sort_by_total(Medal *arr, int n);

/* Sort an array of Medal entries by gold medal count (ascending). */
void medal_sort_by_gold(Medal *arr, int n);

/* Return the index of the entry with the maximum total medal count.
   Returns -1 if n <= 0. */
int medal_max_total_index(const Medal *arr, int n);

/* Return the index of the entry with the minimum total medal count.
   Returns -1 if n <= 0. */
int medal_min_total_index(const Medal *arr, int n);

#ifdef __cplusplus
}
#endif

#endif /* MEDAL_H */
