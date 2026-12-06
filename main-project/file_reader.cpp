#include "file_reader.h"
#include "constants.h"

#include <fstream>
#include <cstring>

void read(const char* file_name, wind_record* array[], int& size)
{
    std::ifstream file(file_name);
    if (file.is_open())
    {
        size = 0;
        char tmp_buffer[MAX_STRING_SIZE];
        while (!file.eof())
        {
            wind_record* item = new wind_record;
            file >> item->day;
            if (file.fail())
            {
                delete item;
                break;
            }
            file >> item->month;
            file >> item->direction;
            file >> item->speed;
            file.getline(tmp_buffer, MAX_STRING_SIZE);
            array[size++] = item;
        }
        file.close();
    }
    else
    {
        throw "Ошибка открытия файла";
    }
}
