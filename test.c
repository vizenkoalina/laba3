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

int run_tests(void) {
    FILE *f = fopen("time.csv", "w");
    if (f == NULL) {
        return 0;
    }
    fprintf(f, "n,straight_selection,hoare\n");
    int sizes[] = {1, 2, 3, 5, 10, 20, 50, 100, 200, 300,
                   400, 500, 600, 700, 800, 900};
    char *filenames[] = {
        "tests/1.txt",
        "tests/2.txt",
        "tests/3.txt",
        "tests/5.txt",
        "tests/10.txt",
        "tests/20.txt",
        "tests/50.txt",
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
    for (int i = 0; i < 16; i++) {
        int n = sizes[i];
        int repeats = 20;
        if (n <= 50) {
            repeats = 1000;
        }
        Queue *original = read_test_file(filenames[i]);
        if (original == NULL) {
            fclose(f);
            return 0;
        }
        float time_straight_selection = 0;
        float time_hoare = 0;
        for (int j = 0; j < repeats; j++) {
            Queue *q_straight_selection = queue_copy(original);
            Queue *q_hoare = queue_copy(original);
            if (q_straight_selection == NULL || q_hoare == NULL) {
                queue_free(q_straight_selection);
                queue_free(q_hoare);
                queue_free(original);
                fclose(f);
                return 0;
            }
            clock_t start = clock();
            sort_straight_selection(q_straight_selection);
            clock_t end = clock();
            time_straight_selection += (float)(end - start) / CLOCKS_PER_SEC;
            start = clock();
            sort_hoare(q_hoare);
            end = clock();
            time_hoare += (float)(end - start) / CLOCKS_PER_SEC;
            queue_free(q_straight_selection);
            queue_free(q_hoare);
        }
        fprintf(f, "%d,%.9f,%.9f\n", n,
                time_straight_selection / repeats, time_hoare / repeats);
        queue_free(original);
    }
    fclose(f);
    return 1;
}