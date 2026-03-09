#pragma once

#include <string>
#include <vector>

namespace snake_editor {

enum class CellType { Empty, Wall, FoodSpawn, SnakeStart };

enum class SnakeDirection { Up, Down, Left, Right };

/// Represents a level being edited in the editor.
/// A 2D grid where each cell can be Empty, Wall, FoodSpawn, or SnakeStart.
/// FoodSpawn and SnakeStart are unique — only one of each is allowed.
class LevelData {
public:
    LevelData();
    LevelData(int width, int height);

    void resize(int width, int height);
    void clear();

    int width() const { return width_; }
    int height() const { return height_; }

    CellType getCell(int x, int y) const;
    void setCell(int x, int y, CellType type);

    SnakeDirection snakeDirection() const { return snakeDir_; }
    void setSnakeDirection(SnakeDirection dir) { snakeDir_ = dir; }

    int snakeStartX() const { return snakeStartX_; }
    int snakeStartY() const { return snakeStartY_; }
    bool hasSnakeStart() const { return hasSnakeStart_; }

    int foodSpawnX() const { return foodSpawnX_; }
    int foodSpawnY() const { return foodSpawnY_; }
    bool hasFoodSpawn() const { return hasFoodSpawn_; }

    const std::string& name() const { return name_; }
    void setName(const std::string& name) { name_ = name; }

    int wallCount() const;
    int cellCount() const { return width_ * height_; }

    bool saveToFile(const std::string& path) const;
    bool loadFromFile(const std::string& path);

private:
    int width_;
    int height_;
    std::vector<std::vector<CellType>> cells_;
    std::string name_;

    int snakeStartX_ = -1;
    int snakeStartY_ = -1;
    SnakeDirection snakeDir_ = SnakeDirection::Right;
    bool hasSnakeStart_ = false;

    int foodSpawnX_ = -1;
    int foodSpawnY_ = -1;
    bool hasFoodSpawn_ = false;

    void initCells();
};

}  // namespace snake_editor
