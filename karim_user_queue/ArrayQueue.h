// ============================================================
// Social Network V3 - Person 1: User class + circular Queue
// File: ArrayQueue.h - circular queue declaration.
// ============================================================

#ifndef ARRAYQUEUE_H
#define ARRAYQUEUE_H

// size of the queue, it must be at least MAX_USERS from Graph.h
const int QUEUE_SIZE = 100;

// circular queue made with a normal array
class ArrayQueue {
private:
    int items[QUEUE_SIZE];
    int front;   // place of the first item
    int rear;    // place where the next item will go
    int count;   // how many items are in the queue

public:
    ArrayQueue();
    bool enqueue(int x);   // returns false if the queue is full
    int dequeue();         // returns -1 if the queue is empty
    bool isEmpty();
    bool isFull();
};

#endif
