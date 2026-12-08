#include "LinkedList.hpp"
#include <iostream>

int main() {
    LinkedList list;

    list.append(10);
    list.append(20);
    list.append(30);

    list.display();

    list.reverse();

    std::cout << "After reversing:\n";
    list.display();

    return 0;
}
