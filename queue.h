#ifndef QUEUE_H
#define QUEUE_H

typedef struct Node {
    int number;
    struct Node *next;
} Node;

typedef struct Queue {
    Node *head;
    Node *tail;
} Queue;

Queue *queue_create(void);
void queue_push(Queue *q, int value);
int queue_pop(Queue *q);
void queue_free(Queue *q);
Queue *queue_copy(Queue *q);

#endif