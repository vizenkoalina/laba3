#include <stdlib.h>
#include "queue.h"

Queue *queue_create(void) {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    if (q == NULL) {
        return NULL;
    }
    q->head = NULL;
    q->tail = NULL;
    return q;
}

void queue_push(Queue *q, int value) {
    Node *new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) {
        return;
    }
    new_node->number = value;
    new_node->next = NULL;
    if (q->head == NULL) {
        q->head = new_node;
        q->tail = new_node;
    } else {
        q->tail->next = new_node;
        q->tail = new_node;
    }
}

int queue_pop(Queue *q) {
    if (q->head == NULL) {
        return 0;
    }
    Node *tmp = q->head;
    int value = tmp->number;
    q->head = q->head->next;
    free(tmp);
    if (q->head == NULL) {
        q->tail = NULL;
    }
    return value;
}

void queue_free(Queue *q) {
    if (q == NULL) {
        return;
    }
    while (q->head != NULL) {
        queue_pop(q);
    }
    free(q);
}

Queue *queue_copy(Queue *q) {
    Queue *copy = queue_create();
    Queue *temp = queue_create();
    if (copy == NULL || temp == NULL) {
        queue_free(copy);
        queue_free(temp);
        return NULL;
    }
    while (q->head != NULL) {
        int val = queue_pop(q);
        queue_push(copy, val);
        queue_push(temp, val);
    }
    while (temp->head != NULL) {
        queue_push(q, queue_pop(temp));
    }
    queue_free(temp);
    return copy;
}