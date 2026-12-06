#include <iostream>
#include <iomanip>
#include "wind_rose.h"
#include "file_reader.h"
#include "filter.h"

using namespace std;

void output(wind_record* record)
{
    cout << setw(2) << setfill('0') << record->day << "."
        << setw(2) << setfill('0') << record->month << " | "
        << setw(10) << setfill(' ') << left << record->direction << " | "
        << fixed << setprecision(1) << record->speed << " м/с" << endl;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "Лабораторная работа №8. GIT\n";
    cout << "Вариант №6. Роза ветров\n";
    cout << "Автор: Максимова Кристина\n";
    cout << "Группа: 26Пинж1д\n\n";

    wind_record* records[MAX_FILE_ROWS_COUNT];
    int size = 0;

    try
    {
        read("data.txt", records, size);

        int choice;
        cout << "Выберите критерий фильтрации:\n";
        cout << "1. Дни с ветром West, NorthWest или North\n";
        cout << "2. Дни со скоростью ветра больше 5 м/с\n";
        cout << "Ваш выбор: ";
        cin >> choice;

        if (choice == 1 || choice == 2)
        {
            bool (*check_func)(wind_record*) = (choice == 1) ? check_wind_direction : check_wind_speed;
            int filtered_size = 0;
            wind_record** filtered = filter(records, size, check_func, filtered_size);

            cout << "\n***** Результат фильтрации *****\n";
            for (int i = 0; i < filtered_size; i++)
            {
                output(filtered[i]);
            }
            delete[] filtered;
        }
        else
        {
            cout << "Некорректный выбор!\n";
        }

        for (int i = 0; i < size; i++)
        {
            delete records[i];
        }
    }
    catch (const char* error)
    {
        cout << error << '\n';
    }

    return 0;
}
