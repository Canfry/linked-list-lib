#include <iostream>


struct Node {
	int data;
	Node* next;
};


class LinkedList {
public:
	LinkedList() {
		head = nullptr;
	}

	// Copy constructor
	LinkedList(const LinkedList& other) : head(nullptr) {
		Node* current = other.head;

		while (current != nullptr) {
			append(current->data);
			current = current->next;
		}
	}

	// Copy assignement operator.
	LinkedList& operator=(const LinkedList& other) {
		if (this != &other) {
			Node* current = head;
			while (current != nullptr) {
				Node* next = current->next;
				delete current;
				current = next;
			}
			// Reset head
			head = nullptr;

			// Copy nodes from other
			current = other.head;

			while (current != nullptr) {
				append(current->data);
				current = current->next;
			}
		}
		return *this;
	}

	// Move constructor. Enable to move ownership. Move semantic
	LinkedList(LinkedList&& other) noexcept : head(other.head) {
		other.head = nullptr;
	}

	// Move assignement operator.
	LinkedList& operator=(LinkedList&& other) noexcept {
		if (this != &other) {
			Node* current = head;

			while (current != nullptr) {
				Node* next = current->next;
				delete current;
				current = next;
			}

			head = other.head;
			other.head = nullptr;
		}

		return *this;
	}

	~LinkedList() {
	    clear();
	}

	void append(int value) {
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

	void prepend(int value) {
		Node* newNode = new Node{value, nullptr};

		newNode->next = head;
		head = newNode;
	}

	void insertAt(std::size_t index, int value) {
		size_t i = 0;
		Node* current = head;

		if (index == 0) {
			prepend(value);
		}

		while (i < index - 1) {
			current = current->next;
			++i;
		}

		Node* newNode = new Node{value, current->next};
		current->next = newNode;
	}

	void remove(int value) {
		// if list is empty
		if (head == nullptr) {
			return;
		}

		// Removing the first node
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

	void removeAt(std::size_t index) {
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

		while (i < index - 1) {
			previous = current;
			current = current->next;
			++i;
		}

		if (current == nullptr) return;
		
		previous->next = current->next;
		delete current;
	}

	 int get(std::size_t index) {

		Node* current = head;
		std::size_t i = 0;

		while (i < index) {
			current = current->next;

			if (current == nullptr) {
				throw std::out_of_range("Index out of range");
			}
			
			++i;
		}

		return current->data;
		
	}


	void reverse() {
		Node* previous = nullptr;
		Node* current = head;
		Node* next = nullptr;

		while (current != nullptr) {

			// Step 1: Save the next node
			next = current->next;

			// Step 2: Reverse the pointer
			current->next = previous;

			// Step 3: Move previous forward
			previous = current;

			// Step 4: Move current forward
			current = next;
		}

		// Update head
		head = previous;
	}
	

	bool search(int value) {
		if (head == nullptr) {
			return false;
		}

		Node* current = head;

		while (current != nullptr) {
			if (current->data == value) {
				return true;
			}
			current = current->next;
		}
		return false;

	}

	std::size_t size() {
		if (head == nullptr) {
			return 0;
		}

		Node* current = head;
		std::size_t count = 0;

		while (current != nullptr) {
			current = current->next;
			++count;
		}
		return count;
	}

	void display() {
		Node* current = head;

		while (current != nullptr) {
			std::cout << current->data << " -> ";
			//std::cout << head->next << " -> ";
			current = current->next;
		}
		std::cout << "nullptr\n";
	}

	void clear() {
		Node* current = head;

		while (current != nullptr) {
			Node* next = current->next;
			delete current;
			current = next;
			delete next;
		}
		head = nullptr;
	}

	
	
private:
	Node* head;
};

int main() {

	LinkedList list;

	list.append(10);
	list.append(20);
	list.append(30);

	list.prepend(5);

	list.remove(20);

	list.insertAt(2, 25);
	list.insertAt(1, 15);

	list.display();

	std::cout << list.get(3) << std::endl;

	// bool search = list.search(50);
	// std::cout << search << std::endl;

	return 0;
}
