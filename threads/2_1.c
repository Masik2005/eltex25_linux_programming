/*
Написать последовательную программу, которая инкрементирует
переменную 180 млн раз*/

#include <stdio.h>
#include <time.h>

int main() {
    unsigned long counter = 0;  
    const unsigned long max_count = 180000000; 

    clock_t start = clock();  

    for (unsigned long i = 0; i < max_count; i++) {
        counter++;
    }

    clock_t end = clock();  
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Результат: %lu\n", counter);
    printf("Время выполнения: %f сек.\n", time_spent);

    return 0;
}
