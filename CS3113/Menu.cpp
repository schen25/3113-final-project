#include "Menu.h"

Menu::Menu()
    : Scene{ { 0.0f, 0.0f }, "#000000" }
{}

Menu::Menu(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode }
{}

Menu::~Menu() { shutdown(); }


void Menu::initialise()
{
    mGameState.nextSceneID = NO_SCENE;
}

void Menu::update(float deltaTime)
{

}

void Menu::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));
    DrawText("Untitled", 415, 180, 50, ColorFromHex("#d4a686"));
    DrawText("Press W, A, S, D to navigate the map.", 325, 260, 20, ColorFromHex("#c1b4a6"));
    DrawText("Press E to interact with an NPC.", 350, 290, 20, ColorFromHex("#c1b4a6"));
    DrawText("Press ENTER to play.", 390, 320, 20, ColorFromHex("#c1b4a6"));
}

void Menu::processInput(){
    if (IsKeyPressed(KEY_ENTER)) mGameState.nextSceneID = LEVEL_A;
}

void Menu::shutdown()
{

}