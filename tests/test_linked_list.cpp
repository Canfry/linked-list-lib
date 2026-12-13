#include <gtest/gtest.h>
#include "LinkedList.hpp"
#include <stdexcept>
#include <utility>

// Empty list
TEST(LinkedListTest, StartsEmpty) {
	LinkedList list;

	EXPECT_EQ(list.size(), 0);
}

// Append Nodes
TEST(LinkedListTest, AppendNodes) {
	LinkedList list;

	list.append(10);
	list.append(20);
	list.append(30);

	EXPECT_EQ(list.size(), 3);
}

// Prepend Node
TEST(LinkedListTest, PrependNode) {
	LinkedList list;

	list.append(10);
	list.prepend(20);

	EXPECT_EQ(list.get(0), 20);
	EXPECT_EQ(list.get(1), 10);
}

// Check the size
TEST(LinkedListTest, checkSize) {
	LinkedList list;

	EXPECT_EQ(list.size(), 0);
	
	list.append(10);
	list.append(20);

	EXPECT_EQ(list.size(), 2);

	list.prepend(5);

	EXPECT_EQ(list.size(), 3);
}

// ============================================
// SEARCHING
// ============================================

TEST(LinkedListTest, searchEmptyList) {
	LinkedList list;

	EXPECT_FALSE(list.search(50));
}

TEST(LinkedListTest, searchExistingValue) {
	LinkedList list;

	list.append(10);
	list.append(20);

	EXPECT_TRUE(list.search(20));
}

TEST(LinkedListTest, searchMissingValue) {
	LinkedList list;

	list.append(10);
	list.append(20);

	EXPECT_FALSE(list.search(50));
}

TEST(LinkedListTest, searchFirstElement) {
	LinkedList list;

	list.append(10);

	EXPECT_TRUE(list.search(10));
}

TEST(LinkedListTest, searchLastElement) {
	LinkedList list;

	list.append(10);
	list.append(20);

	EXPECT_TRUE(list.search(20));
}

// ============================================
// Remove and RemoveAt
// ============================================

TEST(LinkedListTest, removeHead) {
	LinkedList list;

	list.append(10);
	list.append(20);
	list.append(30);

	list.remove(10);

	EXPECT_EQ(list.size(), 2);
	EXPECT_EQ(list.get(0), 20);
	EXPECT_EQ(list.get(1), 30);
	EXPECT_FALSE(list.search(10));
}

TEST(LinkedListTest, RemoveMiddleElement) {
	LinkedList list;

	list.append(10);
	list.append(20);
	list.append(30);

	list.remove(20);

	EXPECT_EQ(list.size(), 2);
	EXPECT_EQ(list.get(0), 10);
	EXPECT_EQ(list.get(1), 30);
	EXPECT_FALSE(list.search(20));
}

TEST(LinkedListTest, RemoveElementDoesntExist) {
	LinkedList list;

	list.append(10);
	list.append(20);
	list.append(30);

	list.remove(50);

	EXPECT_EQ(list.size(), 3);
	EXPECT_EQ(list.get(0), 10);
	EXPECT_EQ(list.get(1), 20);
	EXPECT_EQ(list.get(2), 30);
}

TEST(LinkedListTest, RemoveLastElement) {
	LinkedList list;

	list.append(10);
	list.append(20);
	list.append(30);

	list.remove(30);

	EXPECT_EQ(list.size(), 2);
	EXPECT_EQ(list.get(0), 10);
	EXPECT_EQ(list.get(1), 20);
	EXPECT_FALSE(list.search(30));
}

TEST(LinkedListTest, RemoveFromEmptyList) {
	LinkedList list;

	list.remove(50);

	EXPECT_EQ(list.size(), 0);
}

TEST(LinkedListTest, RemoveValueMoreOccurence) {
	LinkedList list;

	list.append(10);
	list.append(20);
	list.append(10);

	list.remove(10);

	EXPECT_EQ(list.size(), 2);
	EXPECT_EQ(list.get(0), 20);
	EXPECT_EQ(list.get(1), 10);

	list.remove(10);

	EXPECT_EQ(list.size(), 1);
	EXPECT_EQ(list.get(0), 20);
}

TEST(LinkedListTest, RemoveIndexZero) {
	LinkedList list;

	list.append(10);
	list.append(20);
	list.append(10);

	list.removeAt(0);

	EXPECT_EQ(list.size(), 2);
	EXPECT_EQ(list.get(0), 20);
	EXPECT_EQ(list.get(1), 10);
}

TEST(LinkedListTest, RemoveIndexMiddle) {
	LinkedList list;

	list.append(10);
	list.append(20);
	list.append(10);

	list.removeAt(1);

	EXPECT_EQ(list.size(), 2);
	EXPECT_EQ(list.get(0), 10);
	EXPECT_EQ(list.get(1), 10);
}

TEST(LinkedListTest, RemoveIndexLast) {
	LinkedList list;

	list.append(10);
	list.append(20);
	list.append(10);

	list.removeAt(2);

	EXPECT_EQ(list.size(), 2);
	EXPECT_EQ(list.get(0), 10);
	EXPECT_EQ(list.get(1), 20);
}

TEST(LinkedListTest, RemoveIndexOutOfRange) {
	LinkedList list;

	list.append(10);
	list.append(20);
	list.append(10);

	list.removeAt(3);

	EXPECT_EQ(list.size(), 3);
	EXPECT_EQ(list.get(0), 10);
	EXPECT_EQ(list.get(1), 20);
	EXPECT_EQ(list.get(2), 10);
}

TEST(LinkedListTest, RemoveIndexEmptyList) {
	LinkedList list;

	list.removeAt(0);

	EXPECT_EQ(list.size(), 0);
}

// ============================================
// InsertAt and get
// ============================================

TEST(LinkedListTest, InsertIndexZero) {
	LinkedList list;

	list.insertAt(0, 10);

	EXPECT_EQ(list.size(), 1);
	EXPECT_TRUE(list.search(10));
	EXPECT_EQ(list.get(0), 10);

	list.removeAt(0);

	EXPECT_EQ(list.size(), 0);
}

TEST(LinkedListTest, InsertIndexMiddle) {
	LinkedList list;

	list.append(10);
	list.append(30);

	list.insertAt(1, 20);

	EXPECT_EQ(list.size(), 3);
	EXPECT_TRUE(list.search(20));
	EXPECT_EQ(list.get(0), 10);
	EXPECT_EQ(list.get(1), 20);
	EXPECT_EQ(list.get(2), 30);
}

TEST(LinkedListTest, InsertIndexEnd) {
	LinkedList list;

	list.append(10);
	list.append(30);

	list.insertAt(list.size(), 20);

	EXPECT_EQ(list.size(), 3);
	EXPECT_TRUE(list.search(20));
}

TEST(LinkedListTest, InsertIndexOutOfRange) {
	LinkedList list;

	list.append(10);
	list.append(30);

	EXPECT_THROW(list.insertAt(3, 20), std::out_of_range);

	EXPECT_EQ(list.size(), 2);
	EXPECT_EQ(list.get(0), 10);
    EXPECT_EQ(list.get(1), 30);
}

// Get

TEST(LinkedListTest, GetFirstElement) {
	LinkedList list;

	list.append(10);
	list.append(20);
	list.append(30);

    EXPECT_EQ(list.get(0), 10);
	EXPECT_EQ(list.get(1), 20);
}

TEST(LinkedListTest, GetMiddleElement) {
	LinkedList list;

	list.append(10);
	list.append(20);
	list.append(30);

	EXPECT_EQ(list.get(0), 10);
	EXPECT_EQ(list.get(1), 20);
	EXPECT_EQ(list.get(2), 30);
}

TEST(LinkedListTest, GetLastElement) {
	LinkedList list;

	list.append(10);
	list.append(30);

	EXPECT_EQ(list.get(1), 30);
}

TEST(LinkedListTest, GetFromEmptyList) {
	LinkedList list;

	EXPECT_THROW(list.get(0), std::out_of_range);

}

TEST(LinkedListTest, GetIndexOutOfRange) {
	LinkedList list;

	list.append(10);
	list.append(30);

	EXPECT_THROW(list.get(2), std::out_of_range);
}

// ============================================
// Reverse()
// ============================================

TEST(LinkedListTest, ReverseEmptyList) {
    LinkedList list;

    list.reverse();

    EXPECT_EQ(list.size(), 0);
}

TEST(LinkedListTest, ReverseSingleElement) {
    LinkedList list;

    list.append(10);
    list.reverse();

    EXPECT_EQ(list.size(), 1);
    EXPECT_EQ(list.get(0), 10);
}

TEST(LinkedListTest, ReverseTwoElements) {
    LinkedList list;

    list.append(10);
    list.append(20);
    list.reverse();

    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(list.get(0), 20);
    EXPECT_EQ(list.get(1), 10);  
}

TEST(LinkedListTest, ReverseMultipleElements) {
    LinkedList list;

    list.append(10);
    list.append(20);
    list.append(30);
    list.reverse();

    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(list.get(0), 30);
    EXPECT_EQ(list.get(1), 20);
    EXPECT_EQ(list.get(2), 10); 
}

TEST(LinkedListTest, ReverseTwice) {
    LinkedList list;

    list.append(10);
    list.append(20);
    list.append(30);
    list.reverse();
    list.reverse();

    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(list.get(0), 10);
    EXPECT_EQ(list.get(1), 20);
    EXPECT_EQ(list.get(2), 30); 
}

// ============================================
// Clear()
// ============================================

TEST(LinkedListTest, ClearEmptyList) {
    LinkedList list;

    list.clear();

    EXPECT_EQ(list.size(), 0);
}

TEST(LinkedListTest, ClearSingleElement) {
    LinkedList list;

    list.append(10);
    list.clear();

    EXPECT_EQ(list.size(), 0);
}

TEST(LinkedListTest, ClearMultipleElement) {
    LinkedList list;

    list.append(10);
    list.append(20);
    list.append(30);
    list.clear();

    EXPECT_EQ(list.size(), 0);
}

TEST(LinkedListTest, ClearTwice) {
    LinkedList list;

    list.append(10);
    list.clear();
    list.clear();

    EXPECT_EQ(list.size(), 0);
}

TEST(LinkedListTest, AppendAfterClear) {
    LinkedList list;

    list.append(10);
    list.clear();
    list.append(20);

    EXPECT_EQ(list.size(), 1);
    EXPECT_EQ(list.get(0), 20);
}

// ============================================
// Copy Constructor
// ============================================

TEST(LinkedListTest, CopyConstructorEmptyList) {
    LinkedList original;

    LinkedList copy(original);

    EXPECT_EQ(original.size(), 0);

    EXPECT_EQ(copy.size(), 0);
}

TEST(LinkedListTest, CopyConstructorSingleElement) {
    LinkedList original;

    original.append(10);

    LinkedList copy(original);

    EXPECT_EQ(original.size(), 1);
    EXPECT_EQ(original.get(0), 10);
    
    EXPECT_EQ(copy.size(), 1);
    EXPECT_EQ(copy.get(0), 10);
}

TEST(LinkedListTest, CopyConstructorMultipleElements) {
    LinkedList original;

    original.append(10);
    original.append(20);

    LinkedList copy(original);

    EXPECT_EQ(original.size(), 2);
    EXPECT_EQ(original.get(0), 10);
    EXPECT_EQ(original.get(1), 20);

    EXPECT_EQ(copy.size(), 2);
    EXPECT_EQ(copy.get(0), 10);
    EXPECT_EQ(copy.get(1), 20);
}

// Modifying the copy does not modify the original
TEST(LinkedListTest, CopyConstructorIndependence) {
    LinkedList original;

    original.append(10);
    original.append(20);

    LinkedList copy(original);
    copy.reverse();

    EXPECT_EQ(original.size(), 2);
    EXPECT_EQ(original.get(0), 10);
    EXPECT_EQ(original.get(1), 20);

    EXPECT_EQ(copy.size(), 2);
    EXPECT_EQ(copy.get(0), 20);
    EXPECT_EQ(copy.get(1), 10);
}

// ============================================
// Copy Assignment operator
// ============================================

TEST(LinkedListTest, CopyAssignmentEmptyList) {
    LinkedList original;

    LinkedList copy;
    copy = original;

    EXPECT_EQ(original.size(), 0);

    EXPECT_EQ(copy.size(), 0);
}

TEST(LinkedListTest, CopyAssignmentToEmptyList) {
    LinkedList original;

    original.append(10);

    LinkedList copy;

    copy = original;

    EXPECT_EQ(original.size(), 1);
    EXPECT_EQ(original.get(0), 10);
    
    EXPECT_EQ(copy.size(), 1);
    EXPECT_EQ(copy.get(0), 10);
}

TEST(LinkedListTest, CopyAssignmentNotEmptyList) {
    LinkedList original;

    original.append(10);
    original.append(20);

    LinkedList copy;

    copy.append(30);
    copy.append(40);

    copy = original;

    EXPECT_EQ(original.size(), 2);
    EXPECT_EQ(original.get(0), 10);
    EXPECT_EQ(original.get(1), 20);

    EXPECT_EQ(copy.size(), 2);
    EXPECT_EQ(copy.get(0), 10);
    EXPECT_EQ(copy.get(1), 20);
}

// Modifying the copy does not modify the original
TEST(LinkedListTest, CopyAssignmentFromEmptyList) {
    LinkedList original;

    LinkedList copy;
    copy.append(10);
    copy.append(20);

    copy = original;

    EXPECT_EQ(original.size(), 0);

    EXPECT_EQ(copy.size(), 0);
}

TEST(LinkedListTest, CopyAssignmentIndependence) {
    LinkedList original;

    original.append(10);
    original.append(20);

    LinkedList copy;
    copy = original;
    copy.append(30);
    

    EXPECT_EQ(original.size(), 2);
    EXPECT_EQ(original.get(0), 10);
    EXPECT_EQ(original.get(1), 20);

    EXPECT_EQ(copy.size(), 3);
    EXPECT_EQ(copy.get(0), 10);
    EXPECT_EQ(copy.get(1), 20);
    EXPECT_EQ(copy.get(2), 30);
}

TEST(LinkedListTest, CopyAssignmentSelfAssignment) {
    LinkedList original;

    original.append(10);
    original.append(20);

    original = original;

    EXPECT_EQ(original.size(), 2);
    EXPECT_EQ(original.get(0), 10);
    EXPECT_EQ(original.get(1), 20);
}

// ============================================
// MOVE CONSTRUCTOR
// ============================================

TEST(LinkedListTest, MoveConstructorEmptyList) {
    LinkedList original;

    LinkedList moved(std::move(original));

    EXPECT_EQ(original.size(), 0);

    EXPECT_EQ(moved.size(), 0);
}

TEST(LinkedListTest, MoveConstructorSingleElement) {
    LinkedList original;

    original.append(10);

    LinkedList moved(std::move(original));

    EXPECT_EQ(original.size(), 0);

    EXPECT_EQ(moved.size(), 1);
    EXPECT_EQ(moved.get(0), 10);
}

TEST(LinkedListTest, MoveConstructorMultipleElements) {
    LinkedList original;

    original.append(10);
    original.append(20);
    original.append(30);

    LinkedList moved(std::move(original));

    EXPECT_EQ(original.size(), 0);

    EXPECT_EQ(moved.size(), 3);
    EXPECT_EQ(moved.get(0), 10);
    EXPECT_EQ(moved.get(1), 20);
    EXPECT_EQ(moved.get(2), 30);
}

TEST(LinkedListTest, MoveConstructorSourceReuse) {
    LinkedList original;

    original.append(10);
    original.append(20);

    LinkedList moved(std::move(original));

    EXPECT_EQ(original.size(), 0);

    original.append(30);

    EXPECT_EQ(original.size(), 1);
    EXPECT_EQ(original.get(0), 30);

    EXPECT_EQ(moved.size(), 2);
    EXPECT_EQ(moved.get(0), 10);
    EXPECT_EQ(moved.get(1), 20);
}

TEST(LinkedListTest, MoveConstructorDestinationReuse) {
    LinkedList original;

    original.append(10);
    original.append(20);

    LinkedList moved(std::move(original));

    moved.append(30);

    EXPECT_EQ(original.size(), 0);

    EXPECT_EQ(moved.size(), 3);
    EXPECT_EQ(moved.get(0), 10);
    EXPECT_EQ(moved.get(1), 20);
    EXPECT_EQ(moved.get(2), 30);
}
