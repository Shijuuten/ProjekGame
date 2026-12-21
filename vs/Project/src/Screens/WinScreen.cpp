// WinScreen.cpp
#include "WinScreen.h"
#include "Game.h"
#include "Setting.h"

using namespace Engine;

void WinScreen::Init(Game* game) {
    Cleanup();
    Setting* setting = game->GetSetting();
    float w = static_cast<float>(setting->screenWidth);
    float h = static_cast<float>(setting->screenHeight);

    SetupBackground(game, "assets/images/BigBG.png");

    Texture* btnTex = LoadTexture("assets/images/TombolRil.png");
    CreateMenuButton(game, btnTex, 2, 3, 3, 2, 3, 466.0f, 368.0f, "play", 400.0f);
    CreateMenuButton(game, btnTex, 2, 3, 5, 4, 5, 466.0f, 368.0f, "exit", 250.0f);

    currentButtonIndex = 0;
    buttons[currentButtonIndex]->SetButtonState(ButtonState::HOVER);

    CreateMenuText(game, "assets/fonts/Retro.ttf", 100, "Thanks For Play the Game", 1.0f, (w / 2.0f) - 780.0f, h - 300.0f);
    CreateMenuText(game, "assets/fonts/Retro.ttf", 100, "Press Retry to Play Again", 1.0f, (w / 2.0f) - 780.0f, h - 450.0f);
    RegisterMenuInputs(game);
}