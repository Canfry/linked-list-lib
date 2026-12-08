#ifndef LINKED_LIST_HPP
#define LINKED_LIST_HPP

#include <cstddef>
#include <utility>


class LinkedList {
private:

	struct Node {
		int data;
		Node* next;
	};
	
    Node* head;

public:
    // Constructor
    LinkedList();

    // Destructor
    ~LinkedList();

    // Copy constructor
    LinkedList(const LinkedList& other);

    // Copy assignment operator
    LinkedList& operator=(const LinkedList& other);

    // Move constructor
    LinkedList(LinkedList&& other) noexcept;

    // Move assignment operator
    LinkedList& operator=(LinkedList&& other) noexcept;

    // Basic operations
    void append(int value);
    void prepend(int value);
    void display() const;
    void remove(int value);
    bool search(int value) const;
    std::size_t size() const;

    // Index-based operations
    void insertAt(std::size_t index, int value);
    void removeAt(std::size_t index);
    int get(std::size_t index) const;

    // Other operations
    void reverse();
    void clear();
};

#endif // LINKED_LIST_HPP

