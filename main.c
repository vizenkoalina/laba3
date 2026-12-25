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
    Queue *temp = queue_create();
    if (temp == NULL) {
        return;
    }

    
    while (q->head != NULL) {
        int value = queue_pop(q);
        fprintf(f, "%d ", value);
        queue_push(temp, value);
    }
    while (temp->head != NULL) {
        queue_push(q, queue_pop(temp));
    }
    queue_free(temp);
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
    Queue *q_straight_selection = queue_copy(original);
    Queue *q_hoare = queue_copy(original);
    if (q_straight_selection == NULL || q_hoare == NULL) {
        queue_free(q_straight_selection);
        queue_free(q_hoare);
        queue_free(original);
        return;
    }
    printf("Исходная очередь: ");
    write_queue(stdout, original);
    sort_straight_selection(q_straight_selection);
    printf("Сортировка прямым выбором: ");
    write_queue(stdout, q_straight_selection);
    sort_hoare(q_hoare);
    printf("Сортировка Хоара: ");
    write_queue(stdout, q_hoare);
    write_to_file("result.txt", original, q_straight_selection);
    queue_free(original);
    queue_free(q_straight_selection);
    queue_free(q_hoare);
}

int is_number(char *arg) {
    int i = 0;
    if (arg[i] == '-' || arg[i] == '+') {
        i++;
    }
    if (arg[i] == '\0') {
        return 0;
    }
    while (arg[i] != '\0') {
        if (arg[i] < '0' || arg[i] > '9') {
            return 0;
        }
        i++;
    }
    return 1;
}

int is_txt(char *filename) {
    size_t length = strlen(filename);
    return length > 4 && strcmp(filename + length - 4, ".txt") == 0;
}

void show_help(void) {
    printf("Использование: ./laba3 [флаги]\n");
    printf("--file [имя.txt] - вывести содержимое файла (по умолчанию result.txt)\n");
    printf("--test - выполнить замеры времени сортировок\n");
    printf("--help - показать список флагов\n");
    printf("Флаги можно объединять в любом порядке.\n");
    printf("Числовые аргументы рядом с флагами не используются.\n");
}

int read_result(char *filename) {
    char line[1024];
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Не удалось открыть файл %s\n", filename);
        return 0;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        printf("%s", line);
    }
    if (ferror(f)) {
        printf("Ошибка чтения файла %s\n", filename);
        fclose(f);
        return 0;
    }
    fclose(f);
    return 1;
}

int main(int argc, char *argv[]) {
    int file_mode = 0;
    int test_mode = 0;
    int help_mode = 0;
    int status = 0;
    char *filename = "result.txt";
    int repeat;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--file") == 0) {
            file_mode = 1;
            if (i + 1 < argc && strncmp(argv[i + 1], "--", 2) != 0) {
                filename = argv[++i];
                if (!is_txt(filename)) {
                    printf("Ошибка: требуется файл с расширением .txt\n");
                    return 1;
                }
            }
        } else if (strcmp(argv[i], "--test") == 0) {
            test_mode = 1;
        } else if (strcmp(argv[i], "--help") == 0) {
            help_mode = 1;
        } else if (!is_number(argv[i])) {
            printf("Неизвестный аргумент: %s\n", argv[i]);
            printf("Используйте --help\n");
            return 1;
        }
    }
    if (help_mode) {
        show_help();
    }
    if (file_mode && !read_result(filename)) {
        status = 1;
    }
    if (test_mode) {
        if (!run_tests()) {
            printf("Ошибка выполнения тестов\n");
            status = 1;
        } else {
            printf("Результаты сохранены в time.csv\n");
        }
    }
    if (file_mode || test_mode || help_mode) {
        return status;
    }
    if (argc > 1) {
        printf("Ошибка: числовые аргументы без флагов не поддерживаются\n");
        return 1;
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