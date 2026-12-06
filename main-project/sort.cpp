#include "sort.h"
#include <cstring>

void shaker_sort(wind_record** array, int size, int (*cmp)(wind_record* a, wind_record* b))
{
    int left = 0;
    int right = size - 1;
    bool swapped = true;

    while (left < right&& swapped)
    {
        swapped = false;
        for (int i = left; i < right; i++)
        {
            if (cmp(array[i], array[i + 1]) > 0)
            {
                wind_record* temp = array[i];
                array[i] = array[i + 1];
                array[i + 1] = temp;
                swapped = true;
            }
        }
        right--;

        for (int i = right; i > left; i--)
        {
            if (cmp(array[i - 1], array[i]) > 0)
            {
                wind_record* temp = array[i - 1];
                array[i - 1] = array[i];
                array[i] = temp;
                swapped = true;
            }
        }
        left++;
    }
}

void merge_sort_rec(wind_record** array, int left, int right, int (*cmp)(wind_record* a, wind_record* b))
{
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    merge_sort_rec(array, left, mid, cmp);
    merge_sort_rec(array, mid + 1, right, cmp);

    int n1 = mid - left + 1;
    int n2 = right - mid;

    wind_record** L = new wind_record * [n1];
    wind_record** R = new wind_record * [n2];

    for (int i = 0; i < n1; i++) L[i] = array[left + i];
    for (int j = 0; j < n2; j++) R[j] = array[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2)
    {
        if (cmp(L[i], R[j]) <= 0)
            array[k++] = L[i++];
        else
            array[k++] = R[j++];
    }

    while (i < n1) array[k++] = L[i++];
    while (j < n2) array[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void merge_sort(wind_record** array, int size, int (*cmp)(wind_record* a, wind_record* b))
{
    if (size > 1)
    {
        merge_sort_rec(array, 0, size - 1, cmp);
    }
}

int cmp_by_speed_desc(wind_record* a, wind_record* b)
{
    if (a->speed < b->speed) return 1;
    if (a->speed > b->speed) return -1;
    return 0;
}

int cmp_by_dir_month_day_asc(wind_record* a, wind_record* b)
{
    int dir_cmp = strcmp(a->direction, b->direction);
    if (dir_cmp != 0) return dir_cmp;

    if (a->month != b->month) return a->month - b->month;

    return a->day - b->day;
}
