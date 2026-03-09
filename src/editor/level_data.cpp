#include "level_data.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <sstream>

namespace snake_editor {

// --- JSON helpers (minimal, handles only our specific format) ---

static std::string escapeJson(const std::string& s) {
    std::string out;
    for (char c : s) {
        if (c == '"')
            out += "\\\"";
        else if (c == '\\')
            out += "\\\\";
        else
            out += c;
    }
    return out;
}

static const char* dirToStr(SnakeDirection d) {
    switch (d) {
        case SnakeDirection::Up:
            return "Up";
        case SnakeDirection::Down:
            return "Down";
        case SnakeDirection::Left:
            return "Left";
        case SnakeDirection::Right:
            return "Right";
    }
    return "Right";
}

static SnakeDirection strToDir(const std::string& s) {
    if (s == "Up") return SnakeDirection::Up;
    if (s == "Down") return SnakeDirection::Down;
    if (s == "Left") return SnakeDirection::Left;
    return SnakeDirection::Right;
}

static std::string jsonFindStr(const std::string& json, const std::string& key) {
    std::string needle = "\"" + key + "\"";
    auto pos = json.find(needle);
    if (pos == std::string::npos) return "";
    pos = json.find(':', pos + needle.size());
    if (pos == std::string::npos) return "";
    pos = json.find('"', pos + 1);
    if (pos == std::string::npos) return "";
    auto end = json.find('"', pos + 1);
    if (end == std::string::npos) return "";
    return json.substr(pos + 1, end - pos - 1);
}

static int jsonFindInt(const std::string& json, const std::string& key, int def = 0) {
    std::string needle = "\"" + key + "\"";
    auto pos = json.find(needle);
    if (pos == std::string::npos) return def;
    pos = json.find(':', pos + needle.size());
    if (pos == std::string::npos) return def;
    pos++;
    while (pos < json.size() && !std::isdigit(static_cast<unsigned char>(json[pos])) &&
           json[pos] != '-')
        pos++;
    if (pos >= json.size()) return def;
    return std::atoi(json.c_str() + pos);
}

static bool jsonFindBool(const std::string& json, const std::string& key, bool def = false) {
    std::string needle = "\"" + key + "\"";
    auto pos = json.find(needle);
    if (pos == std::string::npos) return def;
    pos = json.find(':', pos + needle.size());
    if (pos == std::string::npos) return def;
    auto segment = json.substr(pos + 1, 20);
    if (segment.find("true") != std::string::npos) return true;
    if (segment.find("false") != std::string::npos) return false;
    return def;
}

// --- LevelData implementation ---

LevelData::LevelData() : LevelData(20, 15) {}

LevelData::LevelData(int width, int height)
    : width_(width), height_(height), name_("Untitled") {
    initCells();
}

void LevelData::initCells() {
    cells_.assign(height_, std::vector<CellType>(width_, CellType::Empty));
}

void LevelData::resize(int width, int height) {
    if (width < 1) width = 1;
    if (height < 1) height = 1;

    std::vector<std::vector<CellType>> newCells(height,
                                                 std::vector<CellType>(width, CellType::Empty));
    int copyW = std::min(width, width_);
    int copyH = std::min(height, height_);
    for (int y = 0; y < copyH; y++) {
        for (int x = 0; x < copyW; x++) {
            newCells[y][x] = cells_[y][x];
        }
    }

    cells_ = std::move(newCells);
    width_ = width;
    height_ = height;

    if (hasSnakeStart_ && (snakeStartX_ >= width_ || snakeStartY_ >= height_)) {
        hasSnakeStart_ = false;
        snakeStartX_ = -1;
        snakeStartY_ = -1;
    }
    if (hasFoodSpawn_ && (foodSpawnX_ >= width_ || foodSpawnY_ >= height_)) {
        hasFoodSpawn_ = false;
        foodSpawnX_ = -1;
        foodSpawnY_ = -1;
    }
}

void LevelData::clear() {
    initCells();
    hasSnakeStart_ = false;
    snakeStartX_ = -1;
    snakeStartY_ = -1;
    hasFoodSpawn_ = false;
    foodSpawnX_ = -1;
    foodSpawnY_ = -1;
}

CellType LevelData::getCell(int x, int y) const {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) return CellType::Empty;
    return cells_[y][x];
}

void LevelData::setCell(int x, int y, CellType type) {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) return;

    // Enforce uniqueness: clear previous unique cell before placing new one
    if (type == CellType::FoodSpawn && hasFoodSpawn_) {
        cells_[foodSpawnY_][foodSpawnX_] = CellType::Empty;
    }
    if (type == CellType::SnakeStart && hasSnakeStart_) {
        cells_[snakeStartY_][snakeStartX_] = CellType::Empty;
    }

    // Update tracking when removing a special cell
    CellType old = cells_[y][x];
    if (old == CellType::FoodSpawn) {
        hasFoodSpawn_ = false;
        foodSpawnX_ = -1;
        foodSpawnY_ = -1;
    }
    if (old == CellType::SnakeStart) {
        hasSnakeStart_ = false;
        snakeStartX_ = -1;
        snakeStartY_ = -1;
    }

    cells_[y][x] = type;

    // Track new special cells
    if (type == CellType::FoodSpawn) {
        foodSpawnX_ = x;
        foodSpawnY_ = y;
        hasFoodSpawn_ = true;
    }
    if (type == CellType::SnakeStart) {
        snakeStartX_ = x;
        snakeStartY_ = y;
        hasSnakeStart_ = true;
    }
}

int LevelData::wallCount() const {
    int count = 0;
    for (int y = 0; y < height_; y++) {
        for (int x = 0; x < width_; x++) {
            if (cells_[y][x] == CellType::Wall) count++;
        }
    }
    return count;
}

bool LevelData::saveToFile(const std::string& path) const {
    std::ofstream file(path);
    if (!file.is_open()) return false;

    file << "{\n";
    file << "  \"name\": \"" << escapeJson(name_) << "\",\n";
    file << "  \"width\": " << width_ << ",\n";
    file << "  \"height\": " << height_ << ",\n";
    file << "  \"hasSnakeStart\": " << (hasSnakeStart_ ? "true" : "false") << ",\n";
    file << "  \"snakeStartX\": " << snakeStartX_ << ",\n";
    file << "  \"snakeStartY\": " << snakeStartY_ << ",\n";
    file << "  \"snakeDirection\": \"" << dirToStr(snakeDir_) << "\",\n";
    file << "  \"hasFoodSpawn\": " << (hasFoodSpawn_ ? "true" : "false") << ",\n";
    file << "  \"foodSpawnX\": " << foodSpawnX_ << ",\n";
    file << "  \"foodSpawnY\": " << foodSpawnY_ << ",\n";
    file << "  \"walls\": [";

    bool first = true;
    for (int y = 0; y < height_; y++) {
        for (int x = 0; x < width_; x++) {
            if (cells_[y][x] == CellType::Wall) {
                if (!first) file << ", ";
                file << "[" << x << ", " << y << "]";
                first = false;
            }
        }
    }

    file << "]\n";
    file << "}\n";

    return file.good();
}

bool LevelData::loadFromFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) return false;

    std::stringstream ss;
    ss << file.rdbuf();
    std::string json = ss.str();

    std::string name = jsonFindStr(json, "name");
    int w = jsonFindInt(json, "width", 20);
    int h = jsonFindInt(json, "height", 15);

    if (w < 1 || w > 200 || h < 1 || h > 200) return false;

    name_ = name.empty() ? "Untitled" : name;
    width_ = w;
    height_ = h;
    initCells();
    hasSnakeStart_ = false;
    hasFoodSpawn_ = false;
    snakeStartX_ = -1;
    snakeStartY_ = -1;
    foodSpawnX_ = -1;
    foodSpawnY_ = -1;

    if (jsonFindBool(json, "hasSnakeStart")) {
        int sx = jsonFindInt(json, "snakeStartX", -1);
        int sy = jsonFindInt(json, "snakeStartY", -1);
        snakeDir_ = strToDir(jsonFindStr(json, "snakeDirection"));
        if (sx >= 0 && sx < width_ && sy >= 0 && sy < height_) {
            cells_[sy][sx] = CellType::SnakeStart;
            snakeStartX_ = sx;
            snakeStartY_ = sy;
            hasSnakeStart_ = true;
        }
    }

    if (jsonFindBool(json, "hasFoodSpawn")) {
        int fx = jsonFindInt(json, "foodSpawnX", -1);
        int fy = jsonFindInt(json, "foodSpawnY", -1);
        if (fx >= 0 && fx < width_ && fy >= 0 && fy < height_) {
            cells_[fy][fx] = CellType::FoodSpawn;
            foodSpawnX_ = fx;
            foodSpawnY_ = fy;
            hasFoodSpawn_ = true;
        }
    }

    // Parse walls: find "walls": [...] and extract [x, y] pairs
    auto wallsPos = json.find("\"walls\"");
    if (wallsPos != std::string::npos) {
        auto arrStart = json.find('[', wallsPos);
        if (arrStart != std::string::npos) {
            // Find matching outer bracket
            int depth = 0;
            size_t arrEnd = arrStart;
            for (size_t i = arrStart; i < json.size(); i++) {
                if (json[i] == '[')
                    depth++;
                else if (json[i] == ']') {
                    depth--;
                    if (depth == 0) {
                        arrEnd = i;
                        break;
                    }
                }
            }

            std::string wallsStr = json.substr(arrStart, arrEnd - arrStart + 1);

            // Parse each inner [x, y] pair
            size_t pos = 0;
            while (pos < wallsStr.size()) {
                pos = wallsStr.find('[', pos + 1);
                if (pos == std::string::npos) break;

                pos++;
                while (pos < wallsStr.size() &&
                       !std::isdigit(static_cast<unsigned char>(wallsStr[pos])) &&
                       wallsStr[pos] != '-')
                    pos++;
                if (pos >= wallsStr.size()) break;
                int wx = std::atoi(wallsStr.c_str() + pos);
                while (pos < wallsStr.size() &&
                       (std::isdigit(static_cast<unsigned char>(wallsStr[pos])) ||
                        wallsStr[pos] == '-'))
                    pos++;

                while (pos < wallsStr.size() &&
                       !std::isdigit(static_cast<unsigned char>(wallsStr[pos])) &&
                       wallsStr[pos] != '-')
                    pos++;
                if (pos >= wallsStr.size()) break;
                int wy = std::atoi(wallsStr.c_str() + pos);
                while (pos < wallsStr.size() &&
                       (std::isdigit(static_cast<unsigned char>(wallsStr[pos])) ||
                        wallsStr[pos] == '-'))
                    pos++;

                if (wx >= 0 && wx < width_ && wy >= 0 && wy < height_) {
                    cells_[wy][wx] = CellType::Wall;
                }
            }
        }
    }

    return true;
}

}  // namespace snake_editor
