#define _CRT_SECURE_NO_WARNINGS // Для работы fopen в Visual Studio
#include <stdio.h>
#include <locale.h>

// Структура из задания (пример)
typedef struct {
    char filmname[20];
    char genre[20];
    int day;
    int month;
    int year;
    int hour;
    int minute;
    int budg; // бюджет
} kinoseans;

// Функция записи массива структур в файл (аналог с картинки)
int writeFile(const char *fname, kinoseans *kino, int size)
{
    FILE *out;
    // Открываем файл для записи ("wt" - write text)
    if ((out = fopen(fname, "wt")) == NULL)
    {
        printf("Ошибка открытия файла для записи\n");
        return 0; // Выход с ошибкой
    }

    // Цикл по всем записям
    for (int i = 0; i < size; i++) {
      
        fprintf(out, "%s %s %d %d %d %d %d %d\n",
            kino[i].filmname,
            kino[i].genre,
            kino[i].day,
            kino[i].month,
            kino[i].year,
            kino[i].hour,
            kino[i].minute,
            kino[i].budg);
    }

    fclose(out);
    return 1; // Успешный выход
}

// Функция для чтения из файла (для проверки)
void readFile(const char *fname)
{
    FILE *in;
    kinoseans temp;
    printf("\n--- Чтение данных из файла %s ---\n", fname);
    printf("%-15s | %-12s | %-10s | %-6s | %s\n", "Фильм", "Жанр", "Дата", "Время", "Бюджет");
    printf("--------------------------------------------------------------------------\n");

    if ((in = fopen(fname, "rt")) == NULL) {
        printf("Ошибка открытия файла для чтения\n");
        return;
    }

    // Чтение до конца файла
    while (fscanf(in, "%19s %19s %d %d %d %d %d %d",
                  temp.filmname, temp.genre, 
                  &temp.day, &temp.month, &temp.year, 
                  &temp.hour, &temp.minute, &temp.budg) == 8) 
    {
        printf("%-15s | %-12s | %02d.%02d.%04d | %02d:%02d  | %d\n", 
               temp.filmname, temp.genre, temp.day, temp.month, temp.year, 
               temp.hour, temp.minute, temp.budg);
    }

    fclose(in);
}

int main(void)
{
    setlocale(LC_ALL, "Russian"); // Для корректного вывода в консоль

  
    kinoseans movies[3] = {
        {"Домик_в_лесу", "Ужасы", 15, 10, 2023, 19, 30, 5000},
        {"Интерстеллар", "Фантастика", 5, 11, 2014, 21, 00, 165000},
        {"Матрица", "Боевик", 31, 03, 1999, 18, 15, 63000}
    };

    int n = sizeof(movies) / sizeof(movies[0]); // Вычисляем количество элементов

    printf("Запись %d записей в файл...\n", n);
    
    // Вызов функции записи
    if (writeFile("kinoseans.txt", movies, n)) {
        printf("Данные успешно записаны!\n");
    }

    // Вызов функции чтения для проверки
    readFile("kinoseans.txt");

    return 0;
}
