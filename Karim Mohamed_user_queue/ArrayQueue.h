// ============================================================
// Social Network V3 - Person 1: User class + circular Queue
// File: ArrayQueue.h - circular array queue declaration.
// ============================================================

#ifndef ARRAYQUEUE_H
#define ARRAYQUEUE_H

// Fixed capacity of the queue. Must be >= MAX_USERS (see Graph.h),
// because BFS enqueues each user at most once.
const int QUEUE_CAPACITY = 100;

// Circular queue of ints, implemented manually with a fixed-size array.
class ArrayQueue {
private:
    int data[QUEUE_CAPACITY];
    int frontIndex;
    int rearIndex;
    int count;

public:
    ArrayQueue();

    bool enqueue(int value);   // false if the queue is full
    bool dequeue(int& value);  // false if the queue is empty
    bool isEmpty() const;
    bool isFull() const;
    int  size() const;
    void clear();
};

#endif // ARRAYQUEUE_H
