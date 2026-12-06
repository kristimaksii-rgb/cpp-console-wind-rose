#ifndef FILTER_H
#define FILTER_H

#include "wind_rose.h"

wind_record** filter(
	wind_record* array[],
	int size,
	bool (check)(wind_record* element),
	int& result_size
);

bool check_wind_direction(wind_record* element);
bool check_wind_speed(wind_record* element);

#endif
