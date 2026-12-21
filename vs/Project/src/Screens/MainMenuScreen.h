// MainMenuScreen.h
#pragma once

#include "MenuScreen.h"

namespace Engine {
    class MainMenuScreen : public MenuScreen {
    public:
        void Init(Game* game) override;
    };
}