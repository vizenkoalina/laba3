#include <stdio.h>
#include <stdlib.h>
#include "sort.h"
#include "queue.h"

void sort_straight(Queue *q) {
    if (q == NULL || queue_is_empty(q)) {
        return;
    }
    int n = queue_size(q);
    int i, j;
    for (i = 0; i < n; i++) {
        int min = queue_pop(q);
        for (j = 1; j < n - i; j++) {
            int cur = queue_pop(q);
            if (cur < min) {
                queue_push(q, min);
                min = cur;
            } else {
                queue_push(q, cur);
            }
        }
        for (j = 0; j < i; j++) {
            queue_push(q, queue_pop(q));
        }
        queue_push(q, min);
    }
}

void sort_hoare(Queue *q) {
    if (q == NULL || queue_is_empty(q)) {
        return;
    }
    int base = queue_pop(q);
    Queue *less = queue_create();
    Queue *greater = queue_create();
    if (less == NULL || greater == NULL) {
        return;
    }
    while (!queue_is_empty(q)) {
        int cur = queue_pop(q);
        if (cur < base) {
            queue_push(less, cur);
        } else {
            queue_push(greater, cur);
        }
    }
    sort_hoare(less);
    sort_hoare(greater);
    while (!queue_is_empty(less)) {
        queue_push(q, queue_pop(less));
    }
    queue_push(q, base);
    while (!queue_is_empty(greater)) {
        queue_push(q, queue_pop(greater));
    }
    queue_free(less);
    queue_free(greater);
}