#include <stdio.h>
#include <string.h>
#include "queue.h"
#include "input.h"
#include "sort.h"
#include "test.h"

void clear_line(void) {
    scanf("%*[^\n]");
    scanf("%*c");
}

void write_queue(FILE *f, Queue *q) {
    Node *cur = q->head;
    while (cur != NULL) {
        fprintf(f, "%d ", cur->number);
        cur = cur->next;
    }
    fprintf(f, "\n");
}

void write_to_file(char *filename, Queue *original, Queue *sorted) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Ошибка открытия файла\n");
        return;
    }
    fprintf(f, "Исходный ряд: ");
    write_queue(f, original);
    fprintf(f, "Отсортированный ряд: ");
    write_queue(f, sorted);
    fclose(f);
}

void run_program(void) {
    char line[1024];
    int i = 0;
    printf("Введите числа через пробел: ");
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return;
    }
    while (line[i] != '\n' && line[i] != '\0') {
        i += 1;
    }
    line[i] = '\0';
    Queue *original = input_read_string(line);
    if (original == NULL) {
        printf("Ошибка ввода или выделения памяти\n");
        return;
    }
    if (original->head == NULL) {
        printf("Очередь пуста\n");
        queue_free(original);
        return;
    }
    Queue *q_straight = queue_copy(original);
    Queue *q_hoare = queue_copy(original);
    if (q_straight == NULL || q_hoare == NULL) {
        queue_free(q_straight);
        queue_free(q_hoare);
        queue_free(original);
        return;
    }
    printf("Исходная очередь: ");
    write_queue(stdout, original);
    sort_straight(q_straight);
    printf("Сортировка прямым выбором: ");
    write_queue(stdout, q_straight);
    sort_hoare(q_hoare);
    printf("Сортировка Хоара: ");
    write_queue(stdout, q_hoare);
    write_to_file("result.txt", original, q_straight);
    queue_free(original);
    queue_free(q_straight);
    queue_free(q_hoare);
}

int main(int argc, char *argv[]) {
    int repeat;
    char line[1024];
    if (argc == 2 && strcmp(argv[1], "--test") == 0) {
        if (!run_tests()) {
            printf("Ошибка выполнения тестов\n");
            return 1;
        }
        printf("Результаты сохранены в time.csv\n");
        return 0;
    }
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        FILE *f = fopen(argv[2], "r");
        if (f == NULL) {
            printf("Не удалось открыть файл\n");
            return 1;
        }
        while (fgets(line, sizeof(line), f) != NULL) {
            printf("%s", line);
        }
        fclose(f);
        return 0;
    }
    do {
        run_program();
        printf("Повторить работу? (1 - да, 0 - нет): ");
        if (scanf("%d", &repeat) != 1) {
            repeat = 0;
        }
        clear_line();
    } while (repeat == 1);
    return 0;
}