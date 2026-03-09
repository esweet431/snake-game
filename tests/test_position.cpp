#include <gtest/gtest.h>
#include "position.h"
#include <unordered_set>

using namespace snake_game;

TEST(PositionTest, DefaultConstructedIsOrigin) {
    Position p;
    EXPECT_EQ(p.x, 0);
    EXPECT_EQ(p.y, 0);
}

TEST(PositionTest, EqualityOnSameCoordinates) {
    Position a{3, 5};
    Position b{3, 5};
    EXPECT_EQ(a, b);
}

TEST(PositionTest, InequalityOnDifferentX) {
    Position a{1, 5};
    Position b{2, 5};
    EXPECT_NE(a, b);
}

TEST(PositionTest, InequalityOnDifferentY) {
    Position a{3, 5};
    Position b{3, 6};
    EXPECT_NE(a, b);
}

TEST(PositionTest, InequalityOnBothDifferent) {
    Position a{1, 2};
    Position b{3, 4};
    EXPECT_NE(a, b);
}

TEST(PositionTest, EqualitySelfComparison) {
    Position p{7, 9};
    EXPECT_EQ(p, p);
}

TEST(PositionTest, NegativeCoordinates) {
    Position a{-1, -2};
    Position b{-1, -2};
    EXPECT_EQ(a, b);
    EXPECT_NE(a, (Position{1, 2}));
}

// stepped() tests
TEST(PositionTest, SteppedUp) {
    Position p{5, 5};
    Position result = p.stepped(Direction::Up);
    EXPECT_EQ(result, (Position{5, 4}));
}

TEST(PositionTest, SteppedDown) {
    Position p{5, 5};
    Position result = p.stepped(Direction::Down);
    EXPECT_EQ(result, (Position{5, 6}));
}

TEST(PositionTest, SteppedLeft) {
    Position p{5, 5};
    Position result = p.stepped(Direction::Left);
    EXPECT_EQ(result, (Position{4, 5}));
}

TEST(PositionTest, SteppedRight) {
    Position p{5, 5};
    Position result = p.stepped(Direction::Right);
    EXPECT_EQ(result, (Position{6, 5}));
}

TEST(PositionTest, SteppedFromOriginUp) {
    Position p{0, 0};
    Position result = p.stepped(Direction::Up);
    EXPECT_EQ(result, (Position{0, -1}));
}

TEST(PositionTest, SteppedDoesNotMutateOriginal) {
    Position p{3, 3};
    p.stepped(Direction::Right);
    EXPECT_EQ(p, (Position{3, 3}));
}

// Hash support
TEST(PositionTest, HashWorksInUnorderedSet) {
    std::unordered_set<Position> positions;
    positions.insert({1, 2});
    positions.insert({3, 4});
    positions.insert({1, 2}); // duplicate

    EXPECT_EQ(positions.size(), 2u);
    EXPECT_TRUE(positions.count({1, 2}) == 1);
    EXPECT_TRUE(positions.count({3, 4}) == 1);
    EXPECT_TRUE(positions.count({5, 6}) == 0);
}
