#include "processing.h"

double process(wind_record* array[], int size, int month)
{
    double sum = 0.0;
    int count = 0;

    for (int i = 0; i < size; i++)
    {
        if (array[i]->month == month)
        {
            sum += array[i]->speed;
            count++;
        }
    }

    if (count == 0)
    {
        return 0.0;
    }

    return sum / count;
}