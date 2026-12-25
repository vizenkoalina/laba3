#include <stdlib.h>
#include "sort.h"

void sort_straight_selection(Queue *q) {
    if (q == NULL || q->head == NULL) {
        return;
    }
    Queue *temp = queue_create();
    if (temp == NULL) {
        return;
    }
    while (q->head != NULL) {
        Node *memlink = q->tail;
        int min = 0;
        int first = 1;
        while (1) {
            int finished = q->head == memlink;
            int cur = queue_pop(q);
            if (first) {
                min = cur;
                first = 0;
            } else if (cur < min) {
                queue_push(q, min);
                min = cur;
            } else {
                queue_push(q, cur);
            }
            if (finished) {
                break;
            }
        }
        queue_push(temp, min);
    }
    while (temp->head != NULL) {
        queue_push(q, queue_pop(temp));
    }
    queue_free(temp);
}

void sort_hoare(Queue *q) { //ВСЕ ХОРОШО НЕ ТРОГАТЬ
    if (q == NULL || q->head == NULL) {
        return;
    }
    Queue *less = queue_create();
    Queue *greater = queue_create();
    if (less == NULL || greater == NULL) {
        queue_free(less);
        queue_free(greater);
        return;
    }
    int base = queue_pop(q);
    while (q->head != NULL) {
        int cur = queue_pop(q);
        if (cur < base) {
            queue_push(less, cur);
        } else {
            queue_push(greater, cur);
        }
    }
    sort_hoare(less);
    sort_hoare(greater);
    while (less->head != NULL) {
        queue_push(q, queue_pop(less));
    }
    queue_push(q, base);
    while (greater->head != NULL) {
        queue_push(q, queue_pop(greater));
    }
    queue_free(less);
    queue_free(greater);
}