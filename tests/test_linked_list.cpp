#include <gtest/gtest.h>
#include "LinkedList.hpp"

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
