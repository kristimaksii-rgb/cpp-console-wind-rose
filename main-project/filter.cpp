#include "filter.h"
#include <cstring>

wind_record** filter(
	wind_record* array[],
	int size,
	bool (*check)( wind_record* element),
	int& result_size)
{
	wind_record** result = new wind_record * [size];
	result_size = 0;
	for (int i = 0; i < size; i++)
	{
		if (check(array[i]))
		{
			result[result_size++] = array[i];
		}
	}
	return result;
}

bool check_wind_direction(wind_record* element)
{
	return strcmp(element->direction, "West") == 0 ||
		strcmp(element->direction, "NorthWest") == 0 ||
		strcmp(element->direction, "North") == 0;
}

bool check_wind_speed(wind_record* element)
{
	return element->speed > 5.0;
}