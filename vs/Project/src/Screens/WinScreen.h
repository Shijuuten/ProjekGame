// WinScreen.h
#pragma once

#include "MenuScreen.h"

namespace Engine {
    class WinScreen : public MenuScreen {
    public:
        void Init(Game* game) override;
    };
}