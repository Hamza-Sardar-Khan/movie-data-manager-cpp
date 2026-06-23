#pragma once
#include "DataStructures.h"

// This file contains the Queue implementation used for BFS in the Graph class

// ==========================================
//  QUEUE IMPLEMENTATION (For BFS)
// ==========================================

// QueueNode: A node in the queue that holds a pointer to a MovieNode
// and a pointer to the next QueueNode.

class QueueNode {
public:
    MovieNode* movie;
	QueueNode* next; // Pointer to the next node in the queue
    QueueNode(MovieNode* m) {
        movie = m;
        next = NULL;
    }
};


// Queue: A simple Queue implementation using linked nodes for BFS traversal.
// It supports enqueue and dequeue operations.
//  Attributes:
//      QueueNode* front : Points to the start of the line(the next item to be processed).
//      QueueNode* rear : Points to the end of the line(where new items are added).
//  Functions:
//      A.enqueue(MovieNode* movie) (Add to back)
//      B.dequeue() : MovieNode* (Remove from front)
//      C.isEmpty() : bool (Check if the queue is empty)

class Queue {
    QueueNode* front;
    QueueNode* rear;
public:
    Queue() {
        front = rear = NULL;
    }

	// isEmpty: Check if the queue is empty
    bool isEmpty() {
        return front == NULL;
    }

	// enqueue: Add a movie to the back of the queue
    void enqueue(MovieNode* movie) {
        QueueNode* temp = new QueueNode(movie);
        if (rear == NULL) {
			front = temp;
            rear = temp;
            return;
        }
        rear->next = temp;
        rear = temp;
    }

	// dequeue: Remove and return the movie at the front of the queue
    MovieNode* dequeue() {
        if (front == NULL) {
            return NULL;
        }

        QueueNode* temp = front;
        MovieNode* movie = front->movie;
        front = front->next;
        if (front == NULL) {
            rear = NULL;
        }
        delete temp;
        return movie;
    }
};