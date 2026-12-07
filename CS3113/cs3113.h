#ifndef CS3113_H
#define CS3113_H
#define LOG(argument) std::cout << argument << '\n'

#include "raylib.h"
#include "rlgl.h"
#include "raymath.h"
#include <math.h>
#include <time.h>
#include <stdio.h>
#include <map>
#include <vector>
#include <string>
#include <iostream>

enum AppStatus   { TERMINATED, RUNNING         };
enum TextureType { SINGLE, ATLAS               };
enum SceneID     { NO_SCENE = -1, MENU, LEVEL_A, LEVEL_B, LEVEL_C, WIN_SCREEN };

constexpr int SCREEN_WIDTH  = 1000,
              SCREEN_HEIGHT = 600,
              FPS           = 120;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };

Color     ColorFromHex(const char *hex);
void      Normalise(Vector2 *vector);
float     GetLength(const Vector2 vector);
Rectangle getUVRectangle(
    const Texture2D *texture, int index, int rows, int cols
);
void      panCamera(Camera2D *camera, const Vector2 *targetPosition);

#endif // CS3113_H
