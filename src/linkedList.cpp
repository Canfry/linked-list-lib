
#include "LinkedList.hpp"

#include <iostream>
#include <stdexcept>

// =====================================
// Constructor and destructor
// =====================================

LinkedList::LinkedList()
    : head(nullptr) {}

LinkedList::~LinkedList() {
    clear();
}

// =====================================
// Copy constructor
// =====================================

LinkedList::LinkedList(const LinkedList& other)
    : head(nullptr) {

    Node* current = other.head;

    while (current != nullptr) {
        append(current->data);
        current = current->next;
    }
}

// =====================================
// Copy assignment operator
// =====================================

LinkedList& LinkedList::operator=(const LinkedList& other) {
    if (this != &other) {
        clear();

        Node* current = other.head;

        while (current != nullptr) {
            append(current->data);
            current = current->next;
        }
    }

    return *this;
}

// =====================================
// Move constructor
// =====================================

LinkedList::LinkedList(LinkedList&& other) noexcept
    : head(other.head) {

    other.head = nullptr;
}

// =====================================
// Move assignment operator
// =====================================

LinkedList& LinkedList::operator=(LinkedList&& other) noexcept {
    if (this != &other) {
        clear();

        head = other.head;
        other.head = nullptr;
    }

    return *this;
}

// =====================================
// Basic operations
// =====================================

void LinkedList::append(int value) {
    Node* newNode = new Node{value, nullptr};

    if (head == nullptr) {
        head = newNode;
        return;
    }

    Node* current = head;

    while (current->next != nullptr) {
        current = current->next;
    }

    current->next = newNode;
}

void LinkedList::prepend(int value) {
    Node* newNode = new Node{value, head};

    head = newNode;
}

void LinkedList::display() const {
    Node* current = head;

    while (current != nullptr) {
        std::cout << current->data << " -> ";
        current = current->next;
    }

    std::cout << "nullptr\n";
}

void LinkedList::remove(int value) {
    if (head == nullptr) {
        return;
    }

    if (head->data == value) {
        Node* temp = head;
        head = head->next;
        delete temp;
        return;
    }

    Node* previous = head;
    Node* current = head->next;

    while (current != nullptr) {
        if (current->data == value) {
            previous->next = current->next;
            delete current;
            return;
        }

        previous = current;
        current = current->next;
    }
}

bool LinkedList::search(int value) const {
    Node* current = head;

    while (current != nullptr) {
        if (current->data == value) {
            return true;
        }

        current = current->next;
    }

    return false;
}

std::size_t LinkedList::size() const {
    Node* current = head;
    std::size_t count = 0;

    while (current != nullptr) {
        ++count;
        current = current->next;
    }

    return count;
}

// =====================================
// Index-based operations
// =====================================

void LinkedList::insertAt(std::size_t index, int value) {
    if (index == 0) {
        prepend(value);
        return;
    }

    Node* current = head;
    std::size_t i = 0;

    while (current != nullptr && i < index - 1) {
        current = current->next;
        ++i;
    }

    if (current == nullptr) {
        throw std::out_of_range("Index out of range");
    }

    Node* newNode = new Node{value, current->next};
    current->next = newNode;
}

void LinkedList::removeAt(std::size_t index) {
    if (head == nullptr) {
        return;
    }

    if (index == 0) {
        Node* temp = head;
        head = head->next;
        delete temp;
        return;
    }

    Node* previous = head;
    Node* current = head->next;
    std::size_t i = 0;

    while (current != nullptr && i < index - 1) {
        previous = current;
        current = current->next;
        ++i;
    }

    if (current == nullptr) {
        return;
    }

    previous->next = current->next;
    delete current;
}

int LinkedList::get(std::size_t index) const {
    Node* current = head;
    std::size_t i = 0;

    while (current != nullptr && i < index) {
        current = current->next;
        ++i;
    }

    if (current == nullptr) {
        throw std::out_of_range("Index out of range");
    }

    return current->data;
}

// =====================================
// Other operations
// =====================================

void LinkedList::reverse() {
    Node* previous = nullptr;
    Node* current = head;
    Node* next = nullptr;

    while (current != nullptr) {
        next = current->next;
        current->next = previous;
        previous = current;
        current = next;
    }

    head = previous;
}

void LinkedList::clear() {
    Node* current = head;

    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }

    head = nullptr;
}
