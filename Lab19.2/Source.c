#define _CRT_SECURE_NO_WARNINGS // Отключаем ошибку C4996 для Visual Studio
#include <stdio.h>
#include <math.h>   // Для функции cos() и константы M_PI

int main(void)
{
    char fname[30] = "temp.txt";
    FILE *out;
    double a, b, h, x, y;
    int mode;

    // 1. Ввод данных с клавиатуры (stdin)
    printf("Введите начало интервала (a): ");
    scanf("%lf", &a);
    printf("Введите конец интервала (b): ");
    scanf("%lf", &b);
    printf("Введите шаг табуляции (h): ");
    scanf("%lf", &h);

    // 2. Выбор режима работы
    printf("\nВыберите действие:\n");
    printf("1 - Записать в новый файл (перезаписать)\n");
    printf("2 - Дозаписать в существующий файл\n");
    printf("Ваш выбор: ");
    scanf("%d", &mode);

    // 3. Открытие файла в нужном режиме
    const char *mode_str;
    if (mode == 1) {
        mode_str = "wt"; // Запись (создает новый или очищает старый)
    } else if (mode == 2) {
        mode_str = "at"; // Дозапись (добавляет в конец)
    } else {
        printf("Неверный режим. Программа завершена.\n");
        return 1;
    }

    if ((out = fopen(fname, mode_str)) == NULL) {
        printf("Ошибка открытия файла!\n");
        return 1;
    }

    // 4. Табулирование и запись в файл
    // Добавляем заголовок только если это новый файл
    if (mode == 1) {
        fprintf(out, "--- Результаты табулирования ---\n");
        fprintf(out, "   x      |      y\n");
        fprintf(out, "----------|----------\n");
    } else {
        fprintf(out, "\n--- Новая серия расчетов ---\n");
    }

    // Защита от бесконечного цикла при h <= 0
    if (h <= 0) {
        printf("Шаг должен быть больше нуля!\n");
        fclose(out);
        return 1;
    }

    for (x = a; x <= b + 1e-9; x += h) { 
        double pi = acos(-1.0); 
        y = x * x + 2 * pi * cos(pi * x);
        
        // Запись в файл. %6.2f - 6 знакомест, 2 после запятой
        fprintf(out, "%8.2f | %8.4f\n", x, y);
    }

    fclose(out);
    printf("\nДанные успешно записаны в файл %s\n", fname);

    return 0;
}
