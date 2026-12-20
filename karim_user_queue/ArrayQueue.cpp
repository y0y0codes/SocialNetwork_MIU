// ============================================================
// Social Network V3 - Person 1: User class + circular Queue
// File: ArrayQueue.cpp - circular queue functions.
// ============================================================

#include "ArrayQueue.h"

ArrayQueue::ArrayQueue() {
    front = 0;
    rear = 0;
    count = 0;
}

bool ArrayQueue::isEmpty() {
    return count == 0;
}

bool ArrayQueue::isFull() {
    return count == QUEUE_SIZE;
}

bool ArrayQueue::enqueue(int x) {
    if (isFull()) {
        return false;
    }
    items[rear] = x;
    rear = (rear + 1) % QUEUE_SIZE;   // after the last place go back to 0 (circular)
    count++;
    return true;
}

int ArrayQueue::dequeue() {
    if (isEmpty()) {
        return -1;
    }
    int x = items[front];
    front = (front + 1) % QUEUE_SIZE;   // circular again
    count--;
    return x;
}
