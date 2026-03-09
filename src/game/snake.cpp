#include "snake.h"

namespace snake_game {

Snake::Snake(Position head, Direction facing)
    : body_{head}
{
    (void)facing; // stored direction is managed by GameState
}

void Snake::move(Direction dir) {
    Position newHead = head().stepped(dir);
    body_.push_front(newHead);

    if (pendingGrow_) {
        pendingGrow_ = false;
    } else {
        body_.pop_back();
    }
}

void Snake::grow() {
    pendingGrow_ = true;
}

const Position& Snake::head() const {
    return body_.front();
}

const Position& Snake::tail() const {
    return body_.back();
}

const std::deque<Position>& Snake::body() const {
    return body_;
}

std::size_t Snake::length() const {
    return body_.size();
}

bool Snake::selfCollision() const {
    if (body_.size() <= 1) return false;
    const auto& h = head();
    for (std::size_t i = 1; i < body_.size(); ++i) {
        if (body_[i] == h) return true;
    }
    return false;
}

} // namespace snake_game
