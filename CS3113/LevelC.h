#ifndef LEVELC_H
#define LEVELC_H

#include "LevelB.h"

class LevelC : public Scene
{
private:
    unsigned int mLevelData[LEVEL_WIDTH * LEVEL_HEIGHT] = {
       24,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, 25,
        2,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  3,
        2,  4,  4,  4, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,  4,  4,  3,
        2, 19, 29, 30,  5,  5,  5, 13, 14, 15, 16, 16, 16, 16, 16, 16,  2,  4,  3,
        2, 29, 29, 30,  5,  5,  5,  5,  5,  5,  5,  5,  5, 16, 16, 16,  2,  4,  3,
        2,  4,  4,  3,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5, 16, 16,  2,  4,  3,
        2,  4,  4,  3,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5, 16, 16,  2,  4,  3,
        2,  4,  4,  3,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5, 16,  2,  4,  3,
        2,  4,  4,  3,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5, 16,  2,  4,  3,
        2,  4,  4,  3,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5, 16, 16,  2,  4,  3,
        2, 20, 20, 21,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  2,  4,  3,
       23,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  2,  4,  3,
       23,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  2,  4,  3,
       26, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 20, 20, 21
    };

public:
    static constexpr float TILE_DIMENSION          = 75.0f,
                           ACCELERATION_OF_GRAVITY = 981.0f,
                           END_GAME_THRESHOLD      = 800.0f;
    static constexpr int NUM_WEBS = 10;

    LevelC();
    LevelC(Vector2 origin, const char *bgHexCode);
    ~LevelC();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
    void processInput() override;
};

#endif // LEVELB_H
