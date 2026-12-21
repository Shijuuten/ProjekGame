// DeathScreen.cpp
#include "DeathScreen.h"
#include "Game.h"
#include "Setting.h"

using namespace Engine;

void DeathScreen::Init(Game* game) {
    Cleanup();
    Setting* setting = game->GetSetting();
    float w = static_cast<float>(setting->screenWidth);
    float h = static_cast<float>(setting->screenHeight);

    SetupBackground(game, "assets/images/BigBG.png");

    Texture* btnTex = LoadTexture("assets/images/YesNo.png");
    CreateMenuButton(game, btnTex, 2, 2, 0, 0, 1, 566.0f, 268.0f, "play", 400.0f);
    CreateMenuButton(game, btnTex, 2, 2, 2, 2, 3, 566.0f, 268.0f, "exit", 250.0f);

    currentButtonIndex = 0;
    buttons[currentButtonIndex]->SetButtonState(ButtonState::HOVER);

    CreateMenuText(game, "assets/fonts/Retro.ttf", 100, "Game Over", 1.5f, (w / 2.0f) - 450.0f, h - 300.0f);
    CreateMenuText(game, "assets/fonts/Retro.ttf", 100, "Play Again?", 0.5f, (w / 2.0f) - 180.0f, h - 450.0f);
    RegisterMenuInputs(game);
}