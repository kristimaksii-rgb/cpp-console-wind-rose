#ifndef SORT_H
#define SORT_H

#include "wind_rose.h"

// Функции сортировки
void shaker_sort(wind_record** array, int size, int (*cmp)(wind_record* a, wind_record* b));
void merge_sort(wind_record** array, int size, int (*cmp)(wind_record* a, wind_record* b));

// Функции сравнения
int cmp_by_speed_desc(wind_record* a, wind_record* b);
int cmp_by_dir_month_day_asc(wind_record* a, wind_record* b);

#endif

