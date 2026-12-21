#pragma once

#include "Game.h"
#include "MainMenuScreen.h"
#include "InGame.h"
#include "DeathScreen.h"
#include "WinScreen.h"

namespace Engine {
    class ProGame : public Game {
    public:
        explicit ProGame(Setting* setting);
        ~ProGame() override = default;

        void Init() override;
        void Update() override;
        void Render() override;

    private:
        MainMenuScreen mainMenuScreen;
        InGame inGameScreen;
        DeathScreen deathScreen;
        WinScreen winScreen;
        Screen* currentScreen = nullptr;
    };
}