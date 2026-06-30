#include "medal.h"
#include <string.h>

void medal_sort_by_total(Medal *arr, int n)
{
    int i, j;
    Medal t;
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - 1; j++)
        {
            if (arr[j].sum > arr[j + 1].sum)
            {
                t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
        }
    }
}

void medal_sort_by_gold(Medal *arr, int n)
{
    int i, j;
    Medal t;
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - 1; j++)
        {
            if (arr[j].goldNumber > arr[j + 1].goldNumber)
            {
                t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
        }
    }
}

int medal_max_total_index(const Medal *arr, int n)
{
    if (n <= 0)
        return -1;
    int maxIdx = 0;
    int i;
    for (i = 1; i < n; i++)
    {
        if (arr[i].sum > arr[maxIdx].sum)
            maxIdx = i;
    }
    return maxIdx;
}

int medal_min_total_index(const Medal *arr, int n)
{
    if (n <= 0)
        return -1;
    int minIdx = 0;
    int i;
    for (i = 1; i < n; i++)
    {
        if (arr[i].sum < arr[minIdx].sum)
            minIdx = i;
    }
    return minIdx;
}
