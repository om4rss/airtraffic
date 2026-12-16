#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <cstddef>
#include <iostream>
#include <iterator>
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
public:
    using iterator_category = forward_iterator_tag;
    using value_type = T;
    using difference_type = ptrdiff_t;
    using pointer = T*;
    using reference = T&;

    explicit ListIterator(Node<T>* p = nullptr) : current(p) {}

    ListIterator& operator++() {
        if (current != nullptr) {
            current = current->next;
        }
        return *this;
    }

    ListIterator operator++(int) {
        ListIterator temp = *this;
        ++(*this);
        return temp;
    }

    T& operator*() const {
        if (current == nullptr) {
            throw runtime_error("Dereferencing end iterator");
        }
        return current->element;
    }

    T* operator->() const {
        if (current == nullptr) {
            throw runtime_error("Dereferencing end iterator");
        }
        return &(current->element);
    }

    bool operator==(const ListIterator& other) const {
        return current == other.current;
    }

    bool operator!=(const ListIterator& other) const {
        return current != other.current;
    }

private:
    Node<T>* current;
};

template <typename T>
class ConstListIterator {
public:
    using iterator_category = forward_iterator_tag;
    using value_type = T;
    using difference_type = ptrdiff_t;
    using pointer = const T*;
    using reference = const T&;

    explicit ConstListIterator(const Node<T>* p = nullptr) : current(p) {}

    ConstListIterator& operator++() {
        if (current != nullptr) {
            current = current->next;
        }
        return *this;
    }

    ConstListIterator operator++(int) {
        ConstListIterator temp = *this;
        ++(*this);
        return temp;
    }

    const T& operator*() const {
        if (current == nullptr) {
            throw runtime_error("Dereferencing end iterator");
        }
        return current->element;
    }

    const T* operator->() const {
        if (current == nullptr) {
            throw runtime_error("Dereferencing end iterator");
        }
        return &(current->element);
    }

    bool operator==(const ConstListIterator& other) const {
        return current == other.current;
    }

    bool operator!=(const ConstListIterator& other) const {
        return current != other.current;
    }

private:
    const Node<T>* current;
};

template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    int size;

    Node<T>* getNodeAt(int index) const {
        if (index < 0 || index >= size) {
            throw runtime_error("Index out of range");
        }
        if (index == size - 1) {
            return tail;
        }
        Node<T>* current = head;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }
        return current;
    }

    void copyFrom(const LinkedList<T>& other) {
        Node<T>* current = other.head;
        while (current != nullptr) {
            addLast(current->element);
            current = current->next;
        }
    }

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
        copyFrom(other);
    }

    // Move constructor
    LinkedList(LinkedList<T>&& other) noexcept {
        head = other.head;
        tail = other.tail;
        size = other.size;
        other.head = nullptr;
        other.tail = nullptr;
        other.size = 0;
    }

    // Destructor
    ~LinkedList() {
        clear();
    }

    // Copy assignment operator
    LinkedList<T>& operator=(const LinkedList<T>& other) {
        if (this != &other) {
            clear();
            copyFrom(other);
        }
        return *this;
    }

    // Move assignment operator
    LinkedList<T>& operator=(LinkedList<T>&& other) noexcept {
        if (this != &other) {
            clear();
            head = other.head;
            tail = other.tail;
            size = other.size;
            other.head = nullptr;
            other.tail = nullptr;
            other.size = 0;
        }
        return *this;
    }

    void addFirst(const T& new_data) {
        Node<T>* newNode = new Node<T>(new_data);
        if (head == nullptr) {
            newNode->next = nullptr;
            head = newNode;
            tail = newNode;
        }
        else {
            newNode->next = head;
            head = newNode;
        }
        size++;
    }

    void insertFirst(const T& new_data) {
        addFirst(new_data);
    }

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

    void append(const T& new_data) {
        addLast(new_data);
    }

    void add(const T& element) {
        addLast(element);
    }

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
        return getNodeAt(index)->element;
    }

    const T& get(int index) const {
        return getNodeAt(index)->element;
    }

    T& operator[](int index) {
        return getNodeAt(index)->element;
    }

    const T& operator[](int index) const {
        return getNodeAt(index)->element;
    }

    T set(int index, const T& element) {
        Node<T>* node = getNodeAt(index);
        T oldElement = node->element;
        node->element = element;
        return oldElement;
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

    bool remove(const T& element) {
        Node<T>* prev = nullptr;
        Node<T>* current = head;

        while (current != nullptr) {
            if (current->element == element) {
                if (prev == nullptr) {
                    removeFirst();
                }
                else if (current == tail) {
                    removeLast();
                }
                else {
                    prev->next = current->next;
                    delete current;
                    size--;
                }
                return true;
            }
            prev = current;
            current = current->next;
        }
        return false;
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

    int count() const {
        return size;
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

    bool contains(const T& element) const {
        return search(element);
    }

    int indexOf(const T& element) const {
        Node<T>* current = head;
        for (int i = 0; current != nullptr; i++, current = current->next) {
            if (current->element == element) {
                return i;
            }
        }
        return -1;
    }

    int lastIndexOf(const T& element) const {
        int lastIndex = -1;
        Node<T>* current = head;
        for (int i = 0; current != nullptr; i++, current = current->next) {
            if (current->element == element) {
                lastIndex = i;
            }
        }
        return lastIndex;
    }

    bool isEmpty() const {
        return size == 0;
    }

    int getSize() const {
        return size;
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

    ConstListIterator<T> cbegin() const {
        return ConstListIterator<T>(head);
    }

    ConstListIterator<T> cend() const {
        return ConstListIterator<T>(nullptr);
    }
};

#endif
