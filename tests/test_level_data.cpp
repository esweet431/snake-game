#include <gtest/gtest.h>

#include "level_data.h"

using snake_editor::CellType;
using snake_editor::LevelData;
using snake_editor::SnakeDirection;

// --- Construction ---

TEST(LevelData, DefaultConstructor) {
    LevelData level;
    EXPECT_EQ(level.width(), 20);
    EXPECT_EQ(level.height(), 15);
    EXPECT_EQ(level.name(), "Untitled");
    EXPECT_FALSE(level.hasSnakeStart());
    EXPECT_FALSE(level.hasFoodSpawn());
    EXPECT_EQ(level.wallCount(), 0);
    EXPECT_EQ(level.cellCount(), 20 * 15);
}

TEST(LevelData, ParameterizedConstructor) {
    LevelData level(10, 8);
    EXPECT_EQ(level.width(), 10);
    EXPECT_EQ(level.height(), 8);
    EXPECT_EQ(level.cellCount(), 80);
}

TEST(LevelData, AllCellsEmptyOnConstruction) {
    LevelData level(5, 5);
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 5; x++) {
            EXPECT_EQ(level.getCell(x, y), CellType::Empty)
                << "Cell (" << x << "," << y << ") should be Empty";
        }
    }
}

// --- Cell Placement ---

TEST(LevelData, PlaceWall) {
    LevelData level(10, 10);
    level.setCell(3, 4, CellType::Wall);
    EXPECT_EQ(level.getCell(3, 4), CellType::Wall);
    EXPECT_EQ(level.wallCount(), 1);
}

TEST(LevelData, PlaceMultipleWalls) {
    LevelData level(10, 10);
    level.setCell(0, 0, CellType::Wall);
    level.setCell(9, 9, CellType::Wall);
    level.setCell(5, 5, CellType::Wall);
    EXPECT_EQ(level.wallCount(), 3);
}

TEST(LevelData, RemoveWall) {
    LevelData level(10, 10);
    level.setCell(3, 4, CellType::Wall);
    level.setCell(3, 4, CellType::Empty);
    EXPECT_EQ(level.getCell(3, 4), CellType::Empty);
    EXPECT_EQ(level.wallCount(), 0);
}

TEST(LevelData, OverwriteWallWithWall) {
    LevelData level(10, 10);
    level.setCell(3, 4, CellType::Wall);
    level.setCell(3, 4, CellType::Wall);
    EXPECT_EQ(level.getCell(3, 4), CellType::Wall);
    EXPECT_EQ(level.wallCount(), 1);
}

// --- Food Spawn Uniqueness ---

TEST(LevelData, PlaceFoodSpawn) {
    LevelData level(10, 10);
    level.setCell(5, 5, CellType::FoodSpawn);
    EXPECT_TRUE(level.hasFoodSpawn());
    EXPECT_EQ(level.foodSpawnX(), 5);
    EXPECT_EQ(level.foodSpawnY(), 5);
    EXPECT_EQ(level.getCell(5, 5), CellType::FoodSpawn);
}

TEST(LevelData, FoodSpawnUniqueness_MovesOnSecondPlace) {
    LevelData level(10, 10);
    level.setCell(2, 2, CellType::FoodSpawn);
    level.setCell(7, 7, CellType::FoodSpawn);

    // New food spawn is at (7,7)
    EXPECT_TRUE(level.hasFoodSpawn());
    EXPECT_EQ(level.foodSpawnX(), 7);
    EXPECT_EQ(level.foodSpawnY(), 7);
    EXPECT_EQ(level.getCell(7, 7), CellType::FoodSpawn);

    // Old position should be cleared
    EXPECT_EQ(level.getCell(2, 2), CellType::Empty);
}

TEST(LevelData, RemoveFoodSpawn) {
    LevelData level(10, 10);
    level.setCell(5, 5, CellType::FoodSpawn);
    level.setCell(5, 5, CellType::Empty);
    EXPECT_FALSE(level.hasFoodSpawn());
    EXPECT_EQ(level.getCell(5, 5), CellType::Empty);
}

TEST(LevelData, OverwriteFoodSpawnWithWall) {
    LevelData level(10, 10);
    level.setCell(5, 5, CellType::FoodSpawn);
    level.setCell(5, 5, CellType::Wall);
    EXPECT_FALSE(level.hasFoodSpawn());
    EXPECT_EQ(level.getCell(5, 5), CellType::Wall);
}

// --- Snake Start Uniqueness ---

TEST(LevelData, PlaceSnakeStart) {
    LevelData level(10, 10);
    level.setCell(3, 3, CellType::SnakeStart);
    EXPECT_TRUE(level.hasSnakeStart());
    EXPECT_EQ(level.snakeStartX(), 3);
    EXPECT_EQ(level.snakeStartY(), 3);
    EXPECT_EQ(level.getCell(3, 3), CellType::SnakeStart);
}

TEST(LevelData, SnakeStartUniqueness_MovesOnSecondPlace) {
    LevelData level(10, 10);
    level.setCell(1, 1, CellType::SnakeStart);
    level.setCell(8, 8, CellType::SnakeStart);

    EXPECT_TRUE(level.hasSnakeStart());
    EXPECT_EQ(level.snakeStartX(), 8);
    EXPECT_EQ(level.snakeStartY(), 8);
    EXPECT_EQ(level.getCell(8, 8), CellType::SnakeStart);

    // Old position cleared
    EXPECT_EQ(level.getCell(1, 1), CellType::Empty);
}

TEST(LevelData, RemoveSnakeStart) {
    LevelData level(10, 10);
    level.setCell(3, 3, CellType::SnakeStart);
    level.setCell(3, 3, CellType::Empty);
    EXPECT_FALSE(level.hasSnakeStart());
}

TEST(LevelData, OverwriteSnakeStartWithWall) {
    LevelData level(10, 10);
    level.setCell(3, 3, CellType::SnakeStart);
    level.setCell(3, 3, CellType::Wall);
    EXPECT_FALSE(level.hasSnakeStart());
    EXPECT_EQ(level.getCell(3, 3), CellType::Wall);
}

// --- Snake Direction ---

TEST(LevelData, DefaultSnakeDirection) {
    LevelData level;
    EXPECT_EQ(level.snakeDirection(), SnakeDirection::Right);
}

TEST(LevelData, SetSnakeDirection) {
    LevelData level;
    level.setSnakeDirection(SnakeDirection::Up);
    EXPECT_EQ(level.snakeDirection(), SnakeDirection::Up);
    level.setSnakeDirection(SnakeDirection::Down);
    EXPECT_EQ(level.snakeDirection(), SnakeDirection::Down);
    level.setSnakeDirection(SnakeDirection::Left);
    EXPECT_EQ(level.snakeDirection(), SnakeDirection::Left);
}

// --- Name ---

TEST(LevelData, SetName) {
    LevelData level;
    level.setName("Test Level");
    EXPECT_EQ(level.name(), "Test Level");
}

TEST(LevelData, EmptyName) {
    LevelData level;
    level.setName("");
    EXPECT_EQ(level.name(), "");
}

// --- Bounds Checking ---

TEST(LevelData, GetCellOutOfBoundsReturnsEmpty) {
    LevelData level(5, 5);
    EXPECT_EQ(level.getCell(-1, 0), CellType::Empty);
    EXPECT_EQ(level.getCell(0, -1), CellType::Empty);
    EXPECT_EQ(level.getCell(5, 0), CellType::Empty);
    EXPECT_EQ(level.getCell(0, 5), CellType::Empty);
    EXPECT_EQ(level.getCell(100, 100), CellType::Empty);
    EXPECT_EQ(level.getCell(-100, -100), CellType::Empty);
}

TEST(LevelData, SetCellOutOfBoundsIsIgnored) {
    LevelData level(5, 5);
    level.setCell(-1, 0, CellType::Wall);
    level.setCell(0, -1, CellType::Wall);
    level.setCell(5, 0, CellType::Wall);
    level.setCell(0, 5, CellType::Wall);
    EXPECT_EQ(level.wallCount(), 0);
}

TEST(LevelData, SetFoodSpawnOutOfBoundsIsIgnored) {
    LevelData level(5, 5);
    level.setCell(-1, 0, CellType::FoodSpawn);
    EXPECT_FALSE(level.hasFoodSpawn());
}

TEST(LevelData, SetSnakeStartOutOfBoundsIsIgnored) {
    LevelData level(5, 5);
    level.setCell(100, 100, CellType::SnakeStart);
    EXPECT_FALSE(level.hasSnakeStart());
}

TEST(LevelData, CellAtEdges) {
    LevelData level(5, 5);
    level.setCell(0, 0, CellType::Wall);
    level.setCell(4, 0, CellType::Wall);
    level.setCell(0, 4, CellType::Wall);
    level.setCell(4, 4, CellType::Wall);
    EXPECT_EQ(level.wallCount(), 4);
    EXPECT_EQ(level.getCell(0, 0), CellType::Wall);
    EXPECT_EQ(level.getCell(4, 0), CellType::Wall);
    EXPECT_EQ(level.getCell(0, 4), CellType::Wall);
    EXPECT_EQ(level.getCell(4, 4), CellType::Wall);
}

// --- Clear ---

TEST(LevelData, ClearRemovesAllContent) {
    LevelData level(10, 10);
    level.setCell(1, 1, CellType::Wall);
    level.setCell(2, 2, CellType::Wall);
    level.setCell(5, 5, CellType::FoodSpawn);
    level.setCell(3, 3, CellType::SnakeStart);

    level.clear();

    EXPECT_EQ(level.wallCount(), 0);
    EXPECT_FALSE(level.hasFoodSpawn());
    EXPECT_FALSE(level.hasSnakeStart());
    for (int y = 0; y < 10; y++) {
        for (int x = 0; x < 10; x++) {
            EXPECT_EQ(level.getCell(x, y), CellType::Empty);
        }
    }
}

TEST(LevelData, ClearPreservesDimensions) {
    LevelData level(10, 8);
    level.clear();
    EXPECT_EQ(level.width(), 10);
    EXPECT_EQ(level.height(), 8);
}

// --- Resize ---

TEST(LevelData, ResizeGrow) {
    LevelData level(5, 5);
    level.setCell(2, 2, CellType::Wall);
    level.resize(10, 10);
    EXPECT_EQ(level.width(), 10);
    EXPECT_EQ(level.height(), 10);
    // Existing data preserved
    EXPECT_EQ(level.getCell(2, 2), CellType::Wall);
    // New cells are empty
    EXPECT_EQ(level.getCell(9, 9), CellType::Empty);
}

TEST(LevelData, ResizeShrink) {
    LevelData level(10, 10);
    level.setCell(2, 2, CellType::Wall);
    level.setCell(8, 8, CellType::Wall);
    level.resize(5, 5);
    EXPECT_EQ(level.width(), 5);
    EXPECT_EQ(level.height(), 5);
    EXPECT_EQ(level.getCell(2, 2), CellType::Wall);
    // (8,8) is now out of bounds, should not count
    EXPECT_EQ(level.wallCount(), 1);
}

TEST(LevelData, ResizeRemovesSnakeStartIfOutOfBounds) {
    LevelData level(10, 10);
    level.setCell(8, 8, CellType::SnakeStart);
    EXPECT_TRUE(level.hasSnakeStart());
    level.resize(5, 5);
    EXPECT_FALSE(level.hasSnakeStart());
}

TEST(LevelData, ResizeKeepsSnakeStartIfInBounds) {
    LevelData level(10, 10);
    level.setCell(2, 2, CellType::SnakeStart);
    level.resize(5, 5);
    EXPECT_TRUE(level.hasSnakeStart());
    EXPECT_EQ(level.snakeStartX(), 2);
    EXPECT_EQ(level.snakeStartY(), 2);
}

TEST(LevelData, ResizeRemovesFoodSpawnIfOutOfBounds) {
    LevelData level(10, 10);
    level.setCell(9, 9, CellType::FoodSpawn);
    EXPECT_TRUE(level.hasFoodSpawn());
    level.resize(5, 5);
    EXPECT_FALSE(level.hasFoodSpawn());
}

TEST(LevelData, ResizeKeepsFoodSpawnIfInBounds) {
    LevelData level(10, 10);
    level.setCell(2, 2, CellType::FoodSpawn);
    level.resize(5, 5);
    EXPECT_TRUE(level.hasFoodSpawn());
    EXPECT_EQ(level.foodSpawnX(), 2);
    EXPECT_EQ(level.foodSpawnY(), 2);
}

TEST(LevelData, ResizeClampsToMinimumOneByOne) {
    LevelData level(10, 10);
    level.resize(0, 0);
    EXPECT_EQ(level.width(), 1);
    EXPECT_EQ(level.height(), 1);
}

TEST(LevelData, ResizeNegativeDimensionsClamped) {
    LevelData level(10, 10);
    level.resize(-5, -3);
    EXPECT_EQ(level.width(), 1);
    EXPECT_EQ(level.height(), 1);
}

// --- Edge Case: 1x1 Grid ---

TEST(LevelData, OneByOneGrid) {
    LevelData level(1, 1);
    EXPECT_EQ(level.width(), 1);
    EXPECT_EQ(level.height(), 1);
    EXPECT_EQ(level.cellCount(), 1);
    EXPECT_EQ(level.getCell(0, 0), CellType::Empty);
}

TEST(LevelData, OneByOneGrid_PlaceWall) {
    LevelData level(1, 1);
    level.setCell(0, 0, CellType::Wall);
    EXPECT_EQ(level.getCell(0, 0), CellType::Wall);
    EXPECT_EQ(level.wallCount(), 1);
}

TEST(LevelData, OneByOneGrid_PlaceFoodSpawn) {
    LevelData level(1, 1);
    level.setCell(0, 0, CellType::FoodSpawn);
    EXPECT_TRUE(level.hasFoodSpawn());
    EXPECT_EQ(level.foodSpawnX(), 0);
    EXPECT_EQ(level.foodSpawnY(), 0);
}

TEST(LevelData, OneByOneGrid_PlaceSnakeStart) {
    LevelData level(1, 1);
    level.setCell(0, 0, CellType::SnakeStart);
    EXPECT_TRUE(level.hasSnakeStart());
    EXPECT_EQ(level.snakeStartX(), 0);
    EXPECT_EQ(level.snakeStartY(), 0);
}

// --- Edge Case: Large Grid ---

TEST(LevelData, LargeGrid) {
    LevelData level(200, 200);
    EXPECT_EQ(level.width(), 200);
    EXPECT_EQ(level.height(), 200);
    EXPECT_EQ(level.cellCount(), 40000);

    level.setCell(0, 0, CellType::Wall);
    level.setCell(199, 199, CellType::Wall);
    level.setCell(100, 100, CellType::FoodSpawn);
    level.setCell(50, 50, CellType::SnakeStart);

    EXPECT_EQ(level.wallCount(), 2);
    EXPECT_TRUE(level.hasFoodSpawn());
    EXPECT_TRUE(level.hasSnakeStart());
}

// --- Interaction: Place unique on existing unique ---

TEST(LevelData, PlaceFoodSpawnOnSnakeStart) {
    LevelData level(10, 10);
    level.setCell(5, 5, CellType::SnakeStart);
    level.setCell(5, 5, CellType::FoodSpawn);

    EXPECT_TRUE(level.hasFoodSpawn());
    EXPECT_FALSE(level.hasSnakeStart());
    EXPECT_EQ(level.getCell(5, 5), CellType::FoodSpawn);
}

TEST(LevelData, PlaceSnakeStartOnFoodSpawn) {
    LevelData level(10, 10);
    level.setCell(5, 5, CellType::FoodSpawn);
    level.setCell(5, 5, CellType::SnakeStart);

    EXPECT_TRUE(level.hasSnakeStart());
    EXPECT_FALSE(level.hasFoodSpawn());
    EXPECT_EQ(level.getCell(5, 5), CellType::SnakeStart);
}

TEST(LevelData, PlaceWallOnFoodSpawn) {
    LevelData level(10, 10);
    level.setCell(5, 5, CellType::FoodSpawn);
    level.setCell(5, 5, CellType::Wall);
    EXPECT_FALSE(level.hasFoodSpawn());
    EXPECT_EQ(level.getCell(5, 5), CellType::Wall);
}

TEST(LevelData, PlaceWallOnSnakeStart) {
    LevelData level(10, 10);
    level.setCell(5, 5, CellType::SnakeStart);
    level.setCell(5, 5, CellType::Wall);
    EXPECT_FALSE(level.hasSnakeStart());
    EXPECT_EQ(level.getCell(5, 5), CellType::Wall);
}

// --- Move food/snake to same location as itself (no-op move) ---

TEST(LevelData, FoodSpawnMovedToSameLocation) {
    LevelData level(10, 10);
    level.setCell(5, 5, CellType::FoodSpawn);
    level.setCell(5, 5, CellType::FoodSpawn);
    EXPECT_TRUE(level.hasFoodSpawn());
    EXPECT_EQ(level.foodSpawnX(), 5);
    EXPECT_EQ(level.foodSpawnY(), 5);
    EXPECT_EQ(level.getCell(5, 5), CellType::FoodSpawn);
}

TEST(LevelData, SnakeStartMovedToSameLocation) {
    LevelData level(10, 10);
    level.setCell(3, 3, CellType::SnakeStart);
    level.setCell(3, 3, CellType::SnakeStart);
    EXPECT_TRUE(level.hasSnakeStart());
    EXPECT_EQ(level.snakeStartX(), 3);
    EXPECT_EQ(level.snakeStartY(), 3);
    EXPECT_EQ(level.getCell(3, 3), CellType::SnakeStart);
}
