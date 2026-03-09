#include <gtest/gtest.h>
#include "direction.h"

using namespace snake_game;

TEST(DirectionTest, OppositeOfUpIsDown) {
    EXPECT_EQ(oppositeDirection(Direction::Up), Direction::Down);
}

TEST(DirectionTest, OppositeOfDownIsUp) {
    EXPECT_EQ(oppositeDirection(Direction::Down), Direction::Up);
}

TEST(DirectionTest, OppositeOfLeftIsRight) {
    EXPECT_EQ(oppositeDirection(Direction::Left), Direction::Right);
}

TEST(DirectionTest, OppositeOfRightIsLeft) {
    EXPECT_EQ(oppositeDirection(Direction::Right), Direction::Left);
}

TEST(DirectionTest, OppositeIsInvolution) {
    // opposite(opposite(x)) == x for all directions
    EXPECT_EQ(oppositeDirection(oppositeDirection(Direction::Up)), Direction::Up);
    EXPECT_EQ(oppositeDirection(oppositeDirection(Direction::Down)), Direction::Down);
    EXPECT_EQ(oppositeDirection(oppositeDirection(Direction::Left)), Direction::Left);
    EXPECT_EQ(oppositeDirection(oppositeDirection(Direction::Right)), Direction::Right);
}

TEST(DirectionTest, AllFourDirectionsAreDistinct) {
    EXPECT_NE(Direction::Up, Direction::Down);
    EXPECT_NE(Direction::Up, Direction::Left);
    EXPECT_NE(Direction::Up, Direction::Right);
    EXPECT_NE(Direction::Down, Direction::Left);
    EXPECT_NE(Direction::Down, Direction::Right);
    EXPECT_NE(Direction::Left, Direction::Right);
}
