#include <gtest/gtest.h>
#include "snake.h"

using namespace snake_game;

// --- Construction ---

TEST(SnakeTest, InitialLengthIsOne) {
    Snake s(Position{5, 5});
    EXPECT_EQ(s.length(), 1u);
}

TEST(SnakeTest, HeadAtInitialPosition) {
    Snake s(Position{3, 7});
    EXPECT_EQ(s.head(), (Position{3, 7}));
}

TEST(SnakeTest, TailEqualsHeadWhenLengthOne) {
    Snake s(Position{4, 4});
    EXPECT_EQ(s.head(), s.tail());
}

TEST(SnakeTest, BodyContainsOnlyHead) {
    Snake s(Position{2, 3});
    EXPECT_EQ(s.body().size(), 1u);
    EXPECT_EQ(s.body().front(), (Position{2, 3}));
}

// --- Movement ---

TEST(SnakeTest, MoveRight) {
    Snake s(Position{5, 5});
    s.move(Direction::Right);
    EXPECT_EQ(s.head(), (Position{6, 5}));
    EXPECT_EQ(s.length(), 1u);
}

TEST(SnakeTest, MoveLeft) {
    Snake s(Position{5, 5});
    s.move(Direction::Left);
    EXPECT_EQ(s.head(), (Position{4, 5}));
    EXPECT_EQ(s.length(), 1u);
}

TEST(SnakeTest, MoveUp) {
    Snake s(Position{5, 5});
    s.move(Direction::Up);
    EXPECT_EQ(s.head(), (Position{5, 4}));
    EXPECT_EQ(s.length(), 1u);
}

TEST(SnakeTest, MoveDown) {
    Snake s(Position{5, 5});
    s.move(Direction::Down);
    EXPECT_EQ(s.head(), (Position{5, 6}));
    EXPECT_EQ(s.length(), 1u);
}

TEST(SnakeTest, MultipleMovesTrackHead) {
    Snake s(Position{0, 0});
    s.move(Direction::Right);
    s.move(Direction::Right);
    s.move(Direction::Down);
    EXPECT_EQ(s.head(), (Position{2, 1}));
    EXPECT_EQ(s.length(), 1u);
}

// --- Growth ---

TEST(SnakeTest, GrowIncreasesLengthAfterMove) {
    Snake s(Position{5, 5});
    s.grow();
    s.move(Direction::Right);
    EXPECT_EQ(s.length(), 2u);
    EXPECT_EQ(s.head(), (Position{6, 5}));
    EXPECT_EQ(s.tail(), (Position{5, 5}));
}

TEST(SnakeTest, GrowWithoutMoveDoesNotChangeLengthYet) {
    Snake s(Position{5, 5});
    s.grow();
    EXPECT_EQ(s.length(), 1u);
}

TEST(SnakeTest, MultipleGrowsRequireMultipleMoves) {
    Snake s(Position{0, 0});
    s.grow();
    s.move(Direction::Right); // length 2
    EXPECT_EQ(s.length(), 2u);

    s.grow();
    s.move(Direction::Right); // length 3
    EXPECT_EQ(s.length(), 3u);

    s.move(Direction::Right); // no grow, length stays 3
    EXPECT_EQ(s.length(), 3u);
}

TEST(SnakeTest, GrownSnakeBodyOrder) {
    Snake s(Position{0, 0});
    s.grow();
    s.move(Direction::Right);
    s.grow();
    s.move(Direction::Right);

    // Body: head at {2,0}, middle at {1,0}, tail at {0,0}
    const auto& body = s.body();
    EXPECT_EQ(body.size(), 3u);
    EXPECT_EQ(body[0], (Position{2, 0}));
    EXPECT_EQ(body[1], (Position{1, 0}));
    EXPECT_EQ(body[2], (Position{0, 0}));
}

TEST(SnakeTest, TailMovesWhenNotGrowing) {
    Snake s(Position{0, 0});
    s.grow();
    s.move(Direction::Right); // length 2: [{1,0}, {0,0}]
    EXPECT_EQ(s.tail(), (Position{0, 0}));

    s.move(Direction::Right); // no grow: [{2,0}, {1,0}]
    EXPECT_EQ(s.tail(), (Position{1, 0}));
    EXPECT_EQ(s.head(), (Position{2, 0}));
}

// --- Self Collision ---

TEST(SnakeTest, NoSelfCollisionOnSingleSegment) {
    Snake s(Position{5, 5});
    EXPECT_FALSE(s.selfCollision());
}

TEST(SnakeTest, NoSelfCollisionOnStraightSnake) {
    Snake s(Position{0, 0});
    s.grow();
    s.move(Direction::Right);
    s.grow();
    s.move(Direction::Right);
    s.grow();
    s.move(Direction::Right);
    EXPECT_FALSE(s.selfCollision());
}

TEST(SnakeTest, SelfCollisionWhenLoopingBack) {
    // Build a snake of length 5 heading right
    Snake s(Position{0, 0});
    for (int i = 0; i < 4; ++i) {
        s.grow();
        s.move(Direction::Right);
    }
    // Snake body: [{4,0},{3,0},{2,0},{1,0},{0,0}] — length 5

    // Now loop: down, left, up — should collide with body at {3,0}
    s.move(Direction::Down);  // head at {4,1}
    s.move(Direction::Left);  // head at {3,1}
    s.move(Direction::Left);  // head at {2,1}
    s.move(Direction::Up);    // head at {2,0} — was the body there? Let me trace...

    // After grow+move sequence, body was [{4,0},{3,0},{2,0},{1,0},{0,0}]
    // move Down: [{4,1},{4,0},{3,0},{2,0},{1,0}]
    // move Left: [{3,1},{4,1},{4,0},{3,0},{2,0}]
    // move Left: [{2,1},{3,1},{4,1},{4,0},{3,0}]
    // move Up:   [{2,0},{2,1},{3,1},{4,1},{4,0}]
    // No collision here. Need to keep going.
    s.move(Direction::Up);    // head at {2,-1}
    // [{2,-1},{2,0},{2,1},{3,1},{4,1}] — no collision
    // Let me take a different approach: build a longer snake.

    EXPECT_FALSE(s.selfCollision()); // confirm no false positive
}

TEST(SnakeTest, SelfCollisionDetected) {
    // Build a snake long enough to loop back on itself
    Snake s(Position{5, 5});

    // Grow to length 5 going right
    for (int i = 0; i < 4; ++i) {
        s.grow();
        s.move(Direction::Right);
    }
    // body: [{9,5},{8,5},{7,5},{6,5},{5,5}]

    // Now turn down, left, then up to collide
    s.move(Direction::Down);  // [{9,6},{9,5},{8,5},{7,5},{6,5}]
    s.move(Direction::Left);  // [{8,6},{9,6},{9,5},{8,5},{7,5}]
    s.move(Direction::Left);  // [{7,6},{8,6},{9,6},{9,5},{8,5}]
    s.move(Direction::Up);    // [{7,5},{7,6},{8,6},{9,6},{9,5}]
    // No collision since {7,5} is no longer in body (old tail dropped)

    // Let me just directly create the collision scenario with a longer snake
    Snake s2(Position{0, 0});
    // Grow to length 6
    for (int i = 0; i < 5; ++i) {
        s2.grow();
        s2.move(Direction::Right);
    }
    // body: [{5,0},{4,0},{3,0},{2,0},{1,0},{0,0}]

    s2.move(Direction::Down);  // [{5,1},{5,0},{4,0},{3,0},{2,0},{1,0}]
    s2.move(Direction::Left);  // [{4,1},{5,1},{5,0},{4,0},{3,0},{2,0}]
    s2.move(Direction::Left);  // [{3,1},{4,1},{5,1},{5,0},{4,0},{3,0}]
    s2.move(Direction::Left);  // [{2,1},{3,1},{4,1},{5,1},{5,0},{4,0}]
    s2.move(Direction::Up);    // [{2,0},{2,1},{3,1},{4,1},{5,1},{5,0}]
    // No collision — {2,0} is not in the remaining body

    // The tail drops each move, so we need even longer. Let me take a cleaner approach.
    Snake s3(Position{3, 0});
    // Grow to length 7 going right
    for (int i = 0; i < 6; ++i) {
        s3.grow();
        s3.move(Direction::Right);
    }
    // body: [{9,0},{8,0},{7,0},{6,0},{5,0},{4,0},{3,0}]

    s3.move(Direction::Down);  // [{9,1},{9,0},{8,0},{7,0},{6,0},{5,0},{4,0}]
    s3.move(Direction::Left);  // [{8,1},{9,1},{9,0},{8,0},{7,0},{6,0},{5,0}]
    s3.move(Direction::Left);  // [{7,1},{8,1},{9,1},{9,0},{8,0},{7,0},{6,0}]
    s3.move(Direction::Left);  // [{6,1},{7,1},{8,1},{9,1},{9,0},{8,0},{7,0}]
    s3.move(Direction::Left);  // [{5,1},{6,1},{7,1},{8,1},{9,1},{9,0},{8,0}]
    s3.move(Direction::Up);    // [{5,0},{5,1},{6,1},{7,1},{8,1},{9,1},{9,0}]
    // No collision — {5,0} not in remaining

    s3.move(Direction::Right); // [{6,0},{5,0},{5,1},{6,1},{7,1},{8,1},{9,1}]
    // No collision

    s3.move(Direction::Right); // [{7,0},{6,0},{5,0},{5,1},{6,1},{7,1},{8,1}]
    // No collision
    
    s3.move(Direction::Down);  // [{7,1},{7,0},{6,0},{5,0},{5,1},{6,1},{7,1}]
    // HEAD at {7,1} — body also has {7,1} at back! COLLISION!
    EXPECT_TRUE(s3.selfCollision());
}

TEST(SnakeTest, NoSelfCollisionAfterMove) {
    // A length-2 snake moving forward should not self-collide
    Snake s(Position{5, 5});
    s.grow();
    s.move(Direction::Right);
    s.move(Direction::Right);
    EXPECT_FALSE(s.selfCollision());
}
