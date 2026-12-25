#include <stdlib.h>
#include <string.h>
#include "input.h"

Queue *input_read_string(char *line) {
    Queue *q = queue_create();
    char buffer[1024];
    int i = 0;
    int number;
    int digit;
    int sign;
    if (q == NULL) {
        return NULL;
    }
    if (strlen(line) >= sizeof(buffer)) {
        return q;
    }
    strncpy(buffer, line, strlen(line));
    while (buffer[i] != '\0') {
        if (buffer[i] == ' ') {
            i += 1;
        } else {
            number = 0;
            sign = 1;
            if (buffer[i] == '-') {
                sign = -1;
                i += 1;
            }
            if (buffer[i] < '0' || buffer[i] > '9') {
                queue_free(q);
                return NULL;
            }
            while (buffer[i] != ' ' && buffer[i] != '\0') {
                switch (buffer[i]) {
                    case '0':
                        digit = 0;
                        break;
                    case '1':
                        digit = 1;
                        break;
                    case '2':
                        digit = 2;
                        break;
                    case '3':
                        digit = 3;
                        break;
                    case '4':
                        digit = 4;
                        break;
                    case '5':
                        digit = 5;
                        break;
                    case '6':
                        digit = 6;
                        break;
                    case '7':
                        digit = 7;
                        break;
                    case '8':
                        digit = 8;
                        break;
                    case '9':
                        digit = 9;
                        break;
                    default:
                        queue_free(q);
                        return NULL;
                }
                number = number * 10 + digit;
                i += 1;
            }
            queue_push(q, number * sign);
        }
    }
    return q;
}