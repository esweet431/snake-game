#include <gtest/gtest.h>

TEST(SanityTest, ProjectCompiles) {
    EXPECT_EQ(1 + 1, 2);
}

TEST(SanityTest, TrueIsTrue) {
    EXPECT_TRUE(true);
}
