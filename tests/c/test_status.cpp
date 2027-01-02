#include <lllibx/lllibx.h>
#include <gtest/gtest.h>

TEST(StatusTest, SuccessStatus) {
    // Call llx_status_string with LLX_OK
    const char *result = llx_status_string(LLX_OK);
        
    EXPECT_STREQ(result, "Success");
}

TEST(StatusTest, InvalidArgumentStatus) {
    // Call llx_status_string with LLX_OK
    const char *result = llx_status_string(LLX_INVALID_ARGUMENT);
        
    EXPECT_STREQ(result, "Invalid argument");
}

TEST(StatusTest, OutOfMemoryStatus) {
    // Call llx_status_string with LLX_OK
    const char *result = llx_status_string(LLX_OUT_OF_MEMORY);
        
    EXPECT_STREQ(result, "Out of memory");
}

TEST(StatusTest, OutOfRangeStatus) {
    // Call llx_status_string with LLX_OK
    const char *result = llx_status_string(LLX_OUT_OF_RANGE);
        
    EXPECT_STREQ(result, "Index out of range");
}

TEST(StatusTest, EmptyListStatus) {
    // Call llx_status_string with LLX_OK
    const char *result = llx_status_string(LLX_EMPTY);
        
    EXPECT_STREQ(result, "List is empty");
}

TEST(StatusTest, NotFoundStatus) {
    // Call llx_status_string with LLX_OK
    const char *result = llx_status_string(LLX_NOT_FOUND);
        
    EXPECT_STREQ(result, "Value not found");
}

TEST(StatusTest, OverflowStatus) {
    // Call llx_status_string with LLX_OK
    const char *result = llx_status_string(LLX_OVERFLOW);
        
    EXPECT_STREQ(result, "Overflow");
}

TEST(StatusTest, CopyFailedStatus) {
    // Call llx_status_string with LLX_OK
    const char *result = llx_status_string(LLX_COPY_FAILED);
        
    EXPECT_STREQ(result, "Copy failed");
}
