// ============================================================
// Social Network V3 - Person 1: User class + circular Queue
// File: ArrayQueue.cpp - circular array queue implementation.
// ============================================================

#include "ArrayQueue.h"

ArrayQueue::ArrayQueue() : frontIndex(0), rearIndex(0), count(0) {
    for (int i = 0; i < QUEUE_CAPACITY; i++)
        data[i] = 0;
}

bool ArrayQueue::isEmpty() const {
    return count == 0;
}

bool ArrayQueue::isFull() const {
    return count == QUEUE_CAPACITY;
}

int ArrayQueue::size() const {
    return count;
}

bool ArrayQueue::enqueue(int value) {
    if (isFull())
        return false;
    data[rearIndex] = value;
    rearIndex = (rearIndex + 1) % QUEUE_CAPACITY;   // wrap around
    count++;
    return true;
}

bool ArrayQueue::dequeue(int& value) {
    if (isEmpty())
        return false;
    value = data[frontIndex];
    frontIndex = (frontIndex + 1) % QUEUE_CAPACITY; // wrap around
    count--;
    return true;
}

void ArrayQueue::clear() {
    frontIndex = 0;
    rearIndex = 0;
    count = 0;
}
