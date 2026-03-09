#include <gtest/gtest.h>
#include "grid.h"

using namespace snake_game;

// --- Construction ---

TEST(GridTest, WidthAndHeight) {
    Grid g(10, 20);
    EXPECT_EQ(g.width(), 10);
    EXPECT_EQ(g.height(), 20);
}

TEST(GridTest, CellCount) {
    Grid g(10, 20);
    EXPECT_EQ(g.cellCount(), 200);
}

TEST(GridTest, CellCountSmallGrid) {
    Grid g(1, 1);
    EXPECT_EQ(g.cellCount(), 1);
}

// --- Bounds checking ---

TEST(GridTest, OriginIsInBounds) {
    Grid g(10, 10);
    EXPECT_TRUE(g.inBounds(Position{0, 0}));
}

TEST(GridTest, CenterIsInBounds) {
    Grid g(10, 10);
    EXPECT_TRUE(g.inBounds(Position{5, 5}));
}

TEST(GridTest, MaxCornerIsInBounds) {
    Grid g(10, 10);
    EXPECT_TRUE(g.inBounds(Position{9, 9}));
}

TEST(GridTest, AllCornersInBounds) {
    Grid g(10, 10);
    EXPECT_TRUE(g.inBounds(Position{0, 0}));
    EXPECT_TRUE(g.inBounds(Position{9, 0}));
    EXPECT_TRUE(g.inBounds(Position{0, 9}));
    EXPECT_TRUE(g.inBounds(Position{9, 9}));
}

TEST(GridTest, AllEdgesInBounds) {
    Grid g(5, 5);
    // Top edge
    for (int x = 0; x < 5; ++x) EXPECT_TRUE(g.inBounds(Position{x, 0}));
    // Bottom edge
    for (int x = 0; x < 5; ++x) EXPECT_TRUE(g.inBounds(Position{x, 4}));
    // Left edge
    for (int y = 0; y < 5; ++y) EXPECT_TRUE(g.inBounds(Position{0, y}));
    // Right edge
    for (int y = 0; y < 5; ++y) EXPECT_TRUE(g.inBounds(Position{4, y}));
}

// --- Out of bounds ---

TEST(GridTest, NegativeXOutOfBounds) {
    Grid g(10, 10);
    EXPECT_FALSE(g.inBounds(Position{-1, 5}));
}

TEST(GridTest, NegativeYOutOfBounds) {
    Grid g(10, 10);
    EXPECT_FALSE(g.inBounds(Position{5, -1}));
}

TEST(GridTest, XAtWidthIsOutOfBounds) {
    Grid g(10, 10);
    EXPECT_FALSE(g.inBounds(Position{10, 5}));
}

TEST(GridTest, YAtHeightIsOutOfBounds) {
    Grid g(10, 10);
    EXPECT_FALSE(g.inBounds(Position{5, 10}));
}

TEST(GridTest, BeyondAllBoundaries) {
    Grid g(10, 10);
    EXPECT_FALSE(g.inBounds(Position{-1, -1}));
    EXPECT_FALSE(g.inBounds(Position{10, 10}));
    EXPECT_FALSE(g.inBounds(Position{-1, 10}));
    EXPECT_FALSE(g.inBounds(Position{10, -1}));
}

TEST(GridTest, FarOutOfBounds) {
    Grid g(10, 10);
    EXPECT_FALSE(g.inBounds(Position{100, 100}));
    EXPECT_FALSE(g.inBounds(Position{-100, -100}));
}

// --- Edge cases ---

TEST(GridTest, SingleCellGrid) {
    Grid g(1, 1);
    EXPECT_TRUE(g.inBounds(Position{0, 0}));
    EXPECT_FALSE(g.inBounds(Position{1, 0}));
    EXPECT_FALSE(g.inBounds(Position{0, 1}));
    EXPECT_FALSE(g.inBounds(Position{-1, 0}));
    EXPECT_FALSE(g.inBounds(Position{0, -1}));
}

TEST(GridTest, WideGrid) {
    Grid g(100, 1);
    EXPECT_TRUE(g.inBounds(Position{99, 0}));
    EXPECT_FALSE(g.inBounds(Position{100, 0}));
    EXPECT_FALSE(g.inBounds(Position{0, 1}));
}

TEST(GridTest, TallGrid) {
    Grid g(1, 100);
    EXPECT_TRUE(g.inBounds(Position{0, 99}));
    EXPECT_FALSE(g.inBounds(Position{1, 0}));
    EXPECT_FALSE(g.inBounds(Position{0, 100}));
}
