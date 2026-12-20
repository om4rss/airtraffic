#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
#include <stdexcept>

using namespace std;

template <typename T>
class Node {
public:
    T element;
    Node<T>* next;

    Node() {
        next = nullptr;
    }

    Node(const T& element) {
        this->element = element;
        next = nullptr;
    }
};

template <typename T>
class ListIterator {
private:
    Node<T>* current;

public:
    ListIterator(Node<T>* p) {
        current = p;
    }

    ListIterator& operator++() {
        if (current != nullptr) {
            current = current->next;
        }
        return *this;
    }

    T& operator*() const {
        return current->element;
    }

    bool operator!=(const ListIterator& other) const {
        return current != other.current;
    }
};

template <typename T>
class ConstListIterator {
private:
    const Node<T>* current;

public:
    ConstListIterator(const Node<T>* p) {
        current = p;
    }

    ConstListIterator& operator++() {
        if (current != nullptr) {
            current = current->next;
        }
        return *this;
    }

    const T& operator*() const {
        return current->element;
    }

    bool operator!=(const ConstListIterator& other) const {
        return current != other.current;
    }
};

template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    int size;

public:
    // Constructor
    LinkedList() {
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    // Copy constructor
    LinkedList(const LinkedList<T>& other) {
        head = nullptr;
        tail = nullptr;
        size = 0;
        Node<T>* current = other.head;
        while (current != nullptr) {
            addLast(current->element);
            current = current->next;
        }
    }

    // Destructor
    ~LinkedList() {
        clear();
    }

    // Copy assignment operator
    LinkedList<T>& operator=(const LinkedList<T>& other) {
        if (this != &other) {
            clear();
            Node<T>* current = other.head;
            while (current != nullptr) {
                addLast(current->element);
                current = current->next;
            }
        }
        return *this;
    }

    // Insert at front - O(1)
    void addFirst(const T& new_data) {
        Node<T>* newNode = new Node<T>(new_data);
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else {
            newNode->next = head;
            head = newNode;
        }
        size++;
    }

    // Insert at end (append) - O(1)
    void addLast(const T& new_data) {
        Node<T>* newNode = new Node<T>(new_data);
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
        size++;
    }

    // Insert at index
    void add(int index, const T& element) {
        if (index < 0 || index > size) {
            throw runtime_error("Index out of range");
        }
        else if (index == 0) {
            addFirst(element);
        }
        else if (index == size) {
            addLast(element);
        }
        else {
            Node<T>* current = head;
            for (int i = 1; i < index; i++) {
                current = current->next;
            }
            Node<T>* temp = current->next;
            current->next = new Node<T>(element);
            current->next->next = temp;
            size++;
        }
    }

    T& getFirst() {
        if (size == 0)
            throw runtime_error("No elements in the list");
        return head->element;
    }

    const T& getFirst() const {
        if (size == 0)
            throw runtime_error("No elements in the list");
        return head->element;
    }

    T& getLast() {
        if (size == 0)
            throw runtime_error("No elements in the list");
        return tail->element;
    }

    const T& getLast() const {
        if (size == 0)
            throw runtime_error("No elements in the list");
        return tail->element;
    }

    T& get(int index) {
        if (index < 0 || index >= size)
            throw runtime_error("Index out of range");
        if (index == size - 1)
            return tail->element;

        Node<T>* current = head;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }
        return current->element;
    }

    const T& get(int index) const {
        if (index < 0 || index >= size)
            throw runtime_error("Index out of range");
        if (index == size - 1)
            return tail->element;

        Node<T>* current = head;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }
        return current->element;
    }

    T removeFirst() {
        if (size == 0)
            throw runtime_error("No elements in the list");
        else {
            Node<T>* delptr = head;
            head = head->next;
            size--;
            if (head == nullptr) {
                tail = nullptr;
            }
            T element = delptr->element;
            delete delptr;
            return element;
        }
    }

    T removeLast() {
        if (size == 0)
            throw runtime_error("No elements in the list");
        else if (size == 1) {
            Node<T>* delptr = head;
            head = tail = nullptr;
            size = 0;
            T element = delptr->element;
            delete delptr;
            return element;
        }
        else {
            Node<T>* delptr = head;
            for (int i = 0; i < size - 2; i++)
                delptr = delptr->next;
            Node<T>* temp = tail;
            tail = delptr;
            tail->next = nullptr;
            size--;
            T element = temp->element;
            delete temp;
            return element;
        }
    }

    T removeAt(int index) {
        if (index < 0 || index >= size)
            throw runtime_error("Index out of range");
        else if (index == 0)
            return removeFirst();
        else if (index == size - 1)
            return removeLast();
        else {
            Node<T>* prev = head;
            for (int i = 1; i < index; i++) {
                prev = prev->next;
            }
            Node<T>* current = prev->next;
            prev->next = current->next;
            size--;
            T element = current->element;
            delete current;
            return element;
        }
    }

    void clear() {
        while (head != nullptr) {
            Node<T>* delptr = head;
            head = head->next;
            delete delptr;
        }
        tail = nullptr;
        size = 0;
    }

    void display() const {
        Node<T>* current = head;
        while (current != nullptr) {
            cout << current->element << " -> ";
            current = current->next;
        }
        cout << "NULL" << endl;
    }

    bool search(const T& value) const {
        Node<T>* current = head;
        while (current != nullptr) {
            if (current->element == value) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    int count() const {
        return size;
    }

    int getSize() const {
        return size;
    }

    bool isEmpty() const {
        return size == 0;
    }

    ListIterator<T> begin() {
        return ListIterator<T>(head);
    }

    ListIterator<T> end() {
        return ListIterator<T>(nullptr);
    }

    ConstListIterator<T> begin() const {
        return ConstListIterator<T>(head);
    }

    ConstListIterator<T> end() const {

        return ConstListIterator<T>(nullptr);
    }
};

#endif
