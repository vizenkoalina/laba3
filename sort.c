#include <stdlib.h>
#include "sort.h"

void sort_straight(Queue *q) {
    if (q == NULL || q->head == NULL) {
        return;
    }
    Queue *temp = queue_create();
    if (temp == NULL) {
        return;
    }
    int n = 0; //колво еще не отсорт 
    while (q->head != NULL) {
        queue_push(temp, queue_pop(q));
        n++;
    }
    while (n > 0) {
        int min = queue_pop(temp);
        for (int i = 1; i < n; i++) {
            int cur = queue_pop(temp);
            if (cur < min) {
                queue_push(temp, min);
                min = cur;
            } else {
                queue_push(temp, cur);
            }
        }
        queue_push(q, min);
        n--;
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