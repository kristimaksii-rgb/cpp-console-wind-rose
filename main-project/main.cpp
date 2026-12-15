
#include <iomanip>
#include <windows.h>
#include "wind_rose.h"
#include "file_reader.h"
#include "filter.h"
#include "sort.h"
#include <iostream>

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
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);


    cout << "Лабораторная работа №8. GIT\n";
    cout << "Вариант №6. Роза ветров\n";
    cout << "Автор: Максимова Кристина\n";
    cout << "Группа: 26Пинж1д\n\n";

    wind_record* records[MAX_FILE_ROWS_COUNT];
    int size = 0;

    try
    {
        read("data.txt", records, size);


        cout << "***** Исходные данные *****\n";
        for (int i = 0; i < size; i++)
        {
            output(records[i]);
        }

        int choice;
        cout << "\nВыберите действие:\n";
        cout << "1. Фильтрация: дни с ветром West, NorthWest или North\n";
        cout << "2. Фильтрация: дни со скоростью ветра больше 5 м/с\n";
        cout << "3. Сортировка данных\n";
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
        else if (choice == 3)
        {
            int sort_method, sort_criteria;
            cout << "\nВыберите метод сортировки:\n";
            cout << "1. Шейкерная сортировка (Shaker sort)\n";
            cout << "2. Сортировка слиянием (Merge sort)\n";
            cout << "Ваш выбор: ";
            cin >> sort_method;

            cout << "\nВыберите критерий сортировки:\n";
            cout << "1. По убыванию скорости ветра\n";
            cout << "2. По возрастанию направления, месяца и дня\n";
            cout << "Ваш выбор: ";
            cin >> sort_criteria;

            void (*sort_funcs[])(wind_record**, int, int (*)(wind_record*, wind_record*)) = {
                shaker_sort,
                merge_sort
            };
            int (*cmp_funcs[])(wind_record*, wind_record*) = {
                cmp_by_speed_desc,
                cmp_by_dir_month_day_asc
            };

            if (sort_method >= 1 && sort_method <= 2 && sort_criteria >= 1 && sort_criteria <= 2)
            {
                sort_funcs[sort_method - 1](records, size, cmp_funcs[sort_criteria - 1]);

                cout << "\n***** Результат сортировки *****\n";
                for (int i = 0; i < size; i++)
                {
                    output(records[i]);
                }
            }
            else
            {
                cout << "Некорректный выбор!\n";
            }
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
