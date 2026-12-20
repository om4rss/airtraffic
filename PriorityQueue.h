#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include <stdexcept>
#include "Flight.h"

class Heap {
private:
    Flight* elements;
    int size;
    int capacity;

    void ensureCapacity() {
        if (size >= capacity) {
            int newCapacity = capacity * 2;
            Flight* newElements = new Flight[newCapacity];
            for (int i = 0; i < size; i++) {
                newElements[i] = elements[i];
            }
            delete[] elements;
            elements = newElements;
            capacity = newCapacity;
        }
    }

    bool comesFirst(const Flight& a, const Flight& b) const {
        if (a.priority != b.priority) {
            return a.priority < b.priority;
        }
        if (a.eta != b.eta) {
            return a.eta < b.eta;
        }
        return a.flightId < b.flightId;
    }

public:
    Heap() {
        capacity = 32;
        size = 0;
        elements = new Flight[capacity];
    }

    ~Heap() {
        delete[] elements;
    }

    void add(const Flight& element) {
        ensureCapacity();
        elements[size] = element;
        int currentIndex = size;
        size++;

        while (currentIndex > 0) {
            int parentIndex = (currentIndex - 1) / 2;
            if (comesFirst(elements[currentIndex], elements[parentIndex])) {
                Flight temp = elements[currentIndex];
                elements[currentIndex] = elements[parentIndex];
                elements[parentIndex] = temp;
            } else {
                break;
            }
            currentIndex = parentIndex;
        }
    }

    Flight remove() {
        if (size == 0) {
            throw std::runtime_error("Heap is empty");
        }
        Flight removedObject = elements[0];
        elements[0] = elements[size - 1];
        size--;

        int currentIndex = 0;
        while (currentIndex < size) {
            int leftChild = 2 * currentIndex + 1;
            int rightChild = 2 * currentIndex + 2;

            if (leftChild >= size) {
                break;
            }
            int bestIndex = leftChild;
            if (rightChild < size && comesFirst(elements[rightChild], elements[leftChild])) {
                bestIndex = rightChild;
            }

            if (comesFirst(elements[bestIndex], elements[currentIndex])) {
                Flight temp = elements[bestIndex];
                elements[bestIndex] = elements[currentIndex];
                elements[currentIndex] = temp;
                currentIndex = bestIndex;
            } else {
                break;
            }
        }
        return removedObject;
    }

    int getSize() const {
        return size;
    }

    bool isEmpty() const {
        return size == 0;
    }

    void clear() {
        size = 0;
    }
};

class PriorityQueue {
private:
    Heap heap;

public:
    void push(const Flight& element) {
        heap.add(element);
    }

    Flight pop() {
        return heap.remove();
    }

    int getSize() const {
        return heap.getSize();
    }

    bool isEmpty() const {
        return heap.isEmpty();
    }

    void clear() {
        heap.clear();
    }
};

#endif
