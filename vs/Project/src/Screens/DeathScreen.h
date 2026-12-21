// DeathScreen.h
#pragma once

#include "MenuScreen.h"

namespace Engine {
    class DeathScreen : public MenuScreen {
    public:
        void Init(Game* game) override;
    };
}