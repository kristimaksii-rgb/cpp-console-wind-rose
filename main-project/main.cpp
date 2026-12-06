#include <iostream>
#include <iomanip>
#include "wind_rose.h"
#include "file_reader.h"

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
        for (int i = 0; i < size; i++)
        {
            output(records[i]);
            delete records[i];
        }
    }
    catch (const char* error)
    {
        cout << error << '\n';
    }

    return 0;
}
