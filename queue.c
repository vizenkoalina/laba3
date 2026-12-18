#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

Queue *queue_create(void) {
    Queue *q = malloc(sizeof(Queue));
    if (q == NULL) {
        return NULL;
    }
    q->head = NULL;
    q->tail = NULL;
    return q;
}

int queue_is_empty(Queue *q) {
    return q->head == NULL;
}

void queue_push(Queue *q, int value) {
    Node *new_node = malloc(sizeof(Node));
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

int queue_front(Queue *q) {
    if (q->head == NULL) {
        return 0;
    }
    return q->head->number;
}

void queue_print(Queue *q) {
    Node *cur = q->head;
    while (cur != NULL) {
        printf("%d ", cur->number);
        cur = cur->next;
    }
    printf("\n");
}

void queue_free(Queue *q) {
    Node *cur = q->head;
    while (cur != NULL) {
        Node *tmp = cur;
        cur = cur->next;
        free(tmp);
    }
    free(q);
}
int queue_size(Queue *q) {
    int count = 0;
    Node *cur = q->head;
    while (cur != NULL) {
        count++;
        cur = cur->next;
    }
    return count;
}
Queue *queue_copy(Queue *q) {
    Queue *copy = queue_create();
    Queue *temp = queue_create();
    if (copy == NULL || temp == NULL) {
        return NULL;
    }
    while (!queue_is_empty(q)) {
        int val = queue_pop(q);
        queue_push(copy, val);
        queue_push(temp, val);
    }
    while (!queue_is_empty(temp)) {
        queue_push(q, queue_pop(temp));
    }
    queue_free(temp);
    return copy;
}