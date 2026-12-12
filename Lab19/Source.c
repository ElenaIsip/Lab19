#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int main(void)
{
    char fname[20] = "number.txt"; // имя файла
    FILE* out; // файл чисел
    puts("Создание файла");

    if ((out = fopen(fname, "wt")) == NULL)
    {
        printf("Ошибка открытия файла для записи");
        return 0;
    }

    /*********начало работы с файлом***********/
    fprintf(out, "%d", 5); // ввод числа 5 в файл
    /*********конец работы с файлом ***********/

    fclose(out); // закрыть файл
    return 1;
}
