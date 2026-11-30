#define _CRT_SECURE_NO_WARNINGS     
#include <stdio.h>                  // FILE, fopen, fgetc, fclose, printf, fgets
#include <string.h>                 // strlen

// перевіряє, чи можна відкрити файл для читання; повертає 1 (так) або 0 (ні)
int FileExists(const char* fname)
{
    FILE* f = fopen(fname, "r");    // спроба відкрити файл для читання
    if (f == NULL)                  // fopen повертає NULL, якщо файлу немає
        return 0;
    fclose(f);                      // файл відкрився - закриваємо його
    return 1;
}

// виводить вміст текстового файлу на екран
void PrintTXT(const char* fname)
{
    FILE* f = fopen(fname, "r");    // відкрили файл для читання
    if (f == NULL)
        return;
    int c;                          // fgetc повертає int, а не char: потрібно розрізнити EOF
    while ((c = fgetc(f)) != EOF)   // читаємо по одному символу до кінця файлу
        putchar(c);                 // виводимо символ на екран
    fclose(f);                      // закрили файл
    printf("\n");
}

// з'ясовує, чи є у файлі четвірка сусідніх однакових символів;
// сусідні символи - це символи в одному рядку файлу (кінець рядка розриває послідовність);
// повертає 1, якщо така четвірка є, інакше 0
int HasFourSame(const char* fname)
{
    FILE* f = fopen(fname, "r");    // відкрили файл для читання
    if (f == NULL)
        return 0;

    int prev = EOF;                 // попередній символ (EOF - попереднього ще немає)
    int run = 0;                    // скільки однакових символів підряд закінчується на prev
    int c;                          // поточний символ
    while ((c = fgetc(f)) != EOF)   // читаємо файл по одному символу
    {
        if (c == '\n')              // кінець рядка:
        {
            prev = EOF;             // нова послідовність починається з нового рядка
            run = 0;
            continue;
        }
        if (c == prev)              // символ такий самий, як попередній
            run++;                  // послідовність однакових символів стала довшою
        else
        {
            prev = c;               // інший символ: починаємо нову послідовність
            run = 1;
        }
        if (run == 4)               // набралась четвірка однакових символів
        {
            fclose(f);              // закриваємо файл перед виходом з функції
            return 1;
        }
    }
    fclose(f);                      // кінець файлу, четвірки не знайдено
    return 0;
}

int main()
{
    char fname[100];                // ім'я файлу
    printf("Enter file name: ");
    fgets(fname, sizeof(fname), stdin);         // читаємо ім'я файлу (може містити пробіли)
    fname[strcspn(fname, "\n")] = '\0';         // прибираємо символ кінця рядка, який додає fgets

    if (!FileExists(fname))         // контроль помилки: файл має існувати
    {
        printf("Error opening file '%s'\n", fname);
        return 1;
    }

    printf("\nFile contents:\n");
    PrintTXT(fname);                // вивели вміст файлу на екран

    if (HasFourSame(fname))         // шукаємо четвірку однакових символів
        printf("File contains four identical adjacent characters\n");
    else
        printf("File does not contain four identical adjacent characters\n");
    return 0;
}