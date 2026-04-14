#pragma once

EventQueue


// queue.h snippets
typedef struct {
    Event* buffer;
    int capacity;
    int head;
    int tail;
    int count;
} EventQueue;

EventQueue* queue_create(int capacity) {
    EventQueue* q = malloc(sizeof(EventQueue));
    q->buffer = malloc(sizeof(Event) * capacity);
    q->capacity = capacity;
    q->head = 0;
    q->tail = 0;
    q->count = 0;
    return q;
}

bool queue_enqueue(EventQueue* q, Event e) {
    if (q->count == q->capacity) return false; // Full
    q->buffer[q->tail] = e;
    q->tail = (q->tail + 1) % q->capacity;
    q->count++;
    return true;
}

bool queue_dequeue(EventQueue* q, Event* out) {
    if (q->count == 0) return false; // Empty
    *out = q->buffer[q->head];
    q->head = (q->head + 1) % q->capacity;
    q->count--;
    return true;
}
