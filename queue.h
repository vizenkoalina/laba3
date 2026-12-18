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
int  queue_is_empty(Queue *q);
void queue_push(Queue *q, int value);
int  queue_pop(Queue *q);
int queue_front(Queue *q);
void queue_print(Queue *q);
void queue_free(Queue *q);
int queue_size(Queue *q);
Queue *queue_copy(Queue *q);

#endif