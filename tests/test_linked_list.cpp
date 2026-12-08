#include <gtest/gtest.h>
#include "LinkedList.hpp"


TEST(LinkedListTest, StartsEmpty) {
	LinkedList list;

	EXPECT_EQ(list.size(), 0);
}


TEST(LinkedListTest, AppendNodes) {
	LinkedList list;

	list.append(10);
	list.append(20);
	list.append(30);

	EXPECT_EQ(list.size(), 3);
}

TEST(LinkedListTest, PrependNode) {
	LinkedList list;

	list.append(10);
	list.prepend(20);

	EXPECT_EQ(list.get(0), 20);
	EXPECT_EQ(list.get(1), 10);
}
