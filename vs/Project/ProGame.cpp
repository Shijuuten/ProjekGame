#include "ProGame.h"

using namespace Engine;

ProGame::ProGame(Setting* setting) : Game(setting) {
    screenState = ScreenState::MAIN_MENU;
}

void ProGame::Init() {
    mainMenuScreen.Init(this);
    inGameScreen.Init(this);
    deathScreen.Init(this);
    winScreen.Init(this);
    currentScreen = &mainMenuScreen;
}

void ProGame::Update() {
    switch (screenState) {
    case ScreenState::MAIN_MENU:
        currentScreen = &mainMenuScreen;
        break;
    case ScreenState::IN_GAME:
        currentScreen = &inGameScreen;
        break;
    case ScreenState::DEATH:
        currentScreen = &deathScreen;
        break;
    case ScreenState::WIN:
        currentScreen = &winScreen;
        break;
    }

    if (currentScreen) {
        currentScreen->Update(this);
    }
}

void ProGame::Render() {
    if (currentScreen) {
        currentScreen->Render(this);
    }
}

int main(int argc, char** argv) {
    Setting setting;
    setting.windowTitle = "Platform Jump";
    setting.screenWidth = 1366;
    setting.screenHeight = 768;
    setting.windowFlag = WindowFlag::FULLSCREEN;
    setting.vsync = true;

    ProGame game(&setting);
    game.Run();

    return 0;
}