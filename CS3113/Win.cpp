#include "Win.h"

Win::Win()
    : Scene{ { 0.0f, 0.0f }, "#000000" }
{}

Win::Win(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode }
{}

Win::~Win() { shutdown(); }


void Win::initialise()
{
    mGameState.nextSceneID = NO_SCENE;
    mGameState.winSound = LoadSound("assets/winSound.wav"); // from https://opengameart.org/content/win-sound-effect 
    PlaySound(mGameState.winSound);

}

void Win::update(float deltaTime)
{

}

void Win::processInput(){

}

void Win::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));
    DrawText("You escaped! :D", SCREEN_WIDTH/2-200.0f, SCREEN_HEIGHT/2, 50, ColorFromHex("#1b124f"));
}

void Win::shutdown()
{
    UnloadSound(mGameState.winSound);
    mGameState.winSound = {};
}