#include <stdio.h>
#include <time.h>
#include "queue.h"
#include "sort.h"
#include "test.h"

Queue *read_test_file(char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return NULL;
    }
    Queue *q = queue_create();
    if (q == NULL) {
        fclose(f);
        return NULL;
    }
    int number;
    while (fscanf(f, "%d", &number) == 1) {
        queue_push(q, number);
    }
    fclose(f);
    return q;
}

void run_tests(void) {
    FILE *f = fopen("time.csv", "w");
    if (f == NULL) {
        printf("Ошибка открытия файла\n");
        return;
    }
    fprintf(f, "n,straight,hoare\n");
    char *filenames[] = {
        "tests/100.txt",
        "tests/200.txt",
        "tests/300.txt",
        "tests/400.txt",
        "tests/500.txt",
        "tests/600.txt",
        "tests/700.txt",
        "tests/800.txt",
        "tests/900.txt"
    };
    int i;
    int n;
    clock_t start, end;
    float time_straight, time_hoare;
    for (i = 0; i < 9; i++) {
        n = (i + 1) * 100;
        Queue *original = read_test_file(filenames[i]);
        if (original == NULL) {
            printf("Ошибка чтения %s\n", filenames[i]);
            fclose(f);
            return;
        }
        Queue *q_straight = queue_copy(original);
        Queue *q_hoare = queue_copy(original);
        if (q_straight == NULL || q_hoare == NULL) {
            if (q_straight != NULL) {
                queue_free(q_straight);
            }
            if (q_hoare != NULL) {
                queue_free(q_hoare);
            }
            queue_free(original);
            fclose(f);
            return;
        }
        start = clock();
        sort_straight(q_straight);
        end = clock();
        time_straight = (float)(end - start) / CLOCKS_PER_SEC;
        start = clock();
        sort_hoare(q_hoare);
        end = clock();
        time_hoare = (float)(end - start) / CLOCKS_PER_SEC;
        fprintf(f, "%d,%.9f,%.9f\n", n, time_straight, time_hoare);
        printf("Тест на %d элементов выполнен\n", n);
        queue_free(original);
        queue_free(q_straight);
        queue_free(q_hoare);
    }
    fclose(f);
    printf("Результаты сохранены в time.csv\n");
}