#ifndef LEVELA_H
#define LEVELA_H

#include "Scene.h"

constexpr int LEVEL_WIDTH  =  19,
              LEVEL_HEIGHT =  14;

class LevelA : public Scene
{
private:
    unsigned int mLevelData[LEVEL_WIDTH * LEVEL_HEIGHT] = {
        4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,
        4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,
        4,  4,  4,  4, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,  6,  4,  4,  4,
        4,  4,  4,  3,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  2,  4,  4,
        4,  4,  4,  3,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  2,  4,  4,
        4,  4,  4,  3,  5,  5, 10, 11, 12,  5,  5, 16, 17, 18,  5,  5,  2,  4,  4,
        4,  4,  4,  3,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  2,  4,  4,
        4,  4,  4,  3,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  2,  4,  4,
        4,  4,  4,  3,  5,  5, 13, 14, 15,  5,  5,  7,  8,  9,  5,  5,  2,  4,  4,
        4,  4,  4,  3,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  2,  4,  4,
        4, 20, 20, 21,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  2,  4,  4,
        3,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  2,  4,  4,
        3,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  2,  4,  4,
        4,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  4,  4,  4
    };

public:
    static constexpr float TILE_DIMENSION          = 75.0f,
                           ACCELERATION_OF_GRAVITY = 981.0f,
                           END_GAME_THRESHOLD      = 800.0f;

    LevelA();
    LevelA(Vector2 origin, const char *bgHexCode);
    ~LevelA();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
    void processInput() override;
};

#endif // LEVELA_H
