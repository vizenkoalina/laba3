#include <stdio.h>
#include <stdlib.h>
#include "sort.h"
#include "queue.h"

void sort_straight(Queue *q) {
    if (q == NULL || queue_is_empty(q)) {
        return;
    }
    Queue *original = q;
    Queue *temp = queue_create();
    Queue *result = queue_create();
    if (temp == NULL || result == NULL) {
        return;
    }
    while (!queue_is_empty(original)) {
        int min = queue_pop(original);
        while (!queue_is_empty(original)) {
            int cur = queue_pop(original);
            if (cur < min) {
                queue_push(temp, min);
                min = cur;
            } else {
                queue_push(temp, cur);
            }
        }
        queue_push(result, min);
        while (!queue_is_empty(temp)) {
            queue_push(original, queue_pop(temp));
        }
    }
    while (!queue_is_empty(result)) {
        queue_push(original, queue_pop(result));
    }
    queue_free(temp);
    queue_free(result);
}

void sort_hoare(Queue *q) {
    if (q == NULL || queue_is_empty(q)) {
        return;
    }
    int pivot = queue_pop(q);
    Queue *less = queue_create();
    Queue *greater = queue_create();
    if (less == NULL || greater == NULL) {
        return;
    }
    while (!queue_is_empty(q)) {
        int cur = queue_pop(q);
        if (cur < pivot) {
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
    queue_push(q, pivot);
    while (!queue_is_empty(greater)) {
        queue_push(q, queue_pop(greater));
    }
    queue_free(less);
    queue_free(greater);
}