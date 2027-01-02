#include <lllibx/lllibx.h>
#include <gtest/gtest.h>

#include <array>
#include <new>

TEST(AllocatorTest, DefaultAllocatorInitialization) {
    llx_allocator allocator = llx_allocator_default();

    EXPECT_NE(allocator.allocate, nullptr);
    EXPECT_NE(allocator.deallocate, nullptr);
    EXPECT_EQ(allocator.context, nullptr);
}

TEST(AllocatorTest, AllocateInteger) {
    llx_allocator allocator = llx_allocator_default();

    void* memory = allocator.allocate(sizeof(int), allocator.context);
    ASSERT_NE(memory, nullptr);

    int* value1 = ::new (memory) int(42);
    
    EXPECT_TRUE(*value1 == 42);
    allocator.deallocate(memory, allocator.context);
    
}

TEST(AllocatorTest, AllocateArray) {
    using Numbers = std::array<int, 3>;
    llx_allocator allocator = llx_allocator_default();

    void* memory = allocator.allocate(sizeof(Numbers), allocator.context);
    ASSERT_NE(memory, nullptr);

    Numbers* numbers = ::new (memory) Numbers{10, 20, 30};
    // EXPECT_EQ((*numbers)[0], 10);
    // EXPECT_EQ((*numbers)[1], 20);
    // EXPECT_EQ((*numbers)[2], 30);

    const Numbers expected{10, 20, 30};
    EXPECT_EQ(*numbers, expected);

    allocator.deallocate(memory, allocator.context);
}

TEST(AllocatorTest, ZeroSizeAllocation) {
    llx_allocator allocator = llx_allocator_default();

    void* memory = allocator.allocate(0, allocator.context);
    ASSERT_EQ(memory, nullptr);
}

TEST(AllocatorTest, DeallocateNullPointer) {
    llx_allocator allocator = llx_allocator_default();

    EXPECT_NO_THROW(allocator.deallocate(nullptr, allocator.context));
}

TEST(AllocatorTest, IndependentAllocations) {
    llx_allocator allocator = llx_allocator_default();

    // First allocation
    void* memory1 = allocator.allocate(sizeof(int), allocator.context);
    ASSERT_NE(memory1, nullptr);

    // Second allocation
    void* memory2 = allocator.allocate(sizeof(int), allocator.context);

    if (memory2 == nullptr) {
        allocator.deallocate(memory1, allocator.context);
        FAIL() << "Second allocation failed.";
    }

    // Verify that the allocations are distinct
    if (memory1 == memory2) {
        allocator.deallocate(memory1, allocator.context);
        FAIL() << "Both allocations returned the same address.";
    }

    // Construct the objects
    int* value1 = ::new (memory1) int(42);
    int* value2 = ::new (memory2) int(100);

    EXPECT_EQ(*value1, 42);
    EXPECT_EQ(*value2, 100);

    // Verify independence
    *value1 = 200;

    EXPECT_EQ(*value1, 200);
    EXPECT_EQ(*value2, 100);

    // Release both allocations
    allocator.deallocate(memory1, allocator.context);
    allocator.deallocate(memory2, allocator.context);
}



