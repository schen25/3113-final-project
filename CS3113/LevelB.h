#ifndef LEVELB_H
#define LEVELB_H

#include "LevelA.h"

class LevelB : public Scene
{
private:
    unsigned int mLevelData[LEVEL_WIDTH * LEVEL_HEIGHT] = {
       24,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, 25,
        2,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  3,
        2,  4,  4,  4, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,  4,  4,  3,
        2,  4,  4,  3, 16,  5,  5,  5,  5,  5,  5,  5, 16,  5, 16,  5,  2,  4,  3,
        2,  4,  4,  3, 16,  5, 16,  5,  5,  5,  5,  5,  5,  5,  5,  5,  2,  4,  3,
        2,  4,  4,  3,  5,  5, 16, 16,  5,  5,  5, 16,  5,  5,  5,  5,  2,  4,  3,
        2,  4,  4,  3,  5,  5, 27,  5,  5,  5,  5,  5, 16,  5, 16, 16,  2,  4,  3,
        2,  4,  4,  3, 16,  5, 16,  5, 16,  5,  5, 16, 16,  5, 16, 16,  2,  4,  3,
        2,  4,  4,  3, 16,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  2,  4,  3,
        2,  4,  4,  3,  5,  5,  5,  5,  5,  5,  5,  5,  5, 28, 29, 30,  2,  4,  3,
        2, 20, 20, 21,  5,  5,  5,  5,  5,  5,  5,  5,  5, 31, 32, 33,  2,  4,  3,
       23,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  2,  4,  3,
       23,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  2,  4,  3,
       26, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 20, 20, 21
    };

public:
    static constexpr float TILE_DIMENSION          = 75.0f,
                           ACCELERATION_OF_GRAVITY = 981.0f,
                           END_GAME_THRESHOLD      = 800.0f;

    LevelB();
    LevelB(Vector2 origin, const char *bgHexCode);
    ~LevelB();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
    void processInput() override;
};

#endif // LEVELB_H
