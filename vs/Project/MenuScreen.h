#pragma once

#include "Screen.h"
#include "Button.h"
#include "Text.h"
#include "Texture.h"
#include "Sprite.h"

#include <vector>
#include <string>

namespace Engine {
    class MenuScreen : public Screen {
    public:
        ~MenuScreen() override;

        void Update(Game* game) override;
        void Render(Game* game) override;

    protected:
        int currentButtonIndex = 0;
        std::vector<Button*> buttons;
        std::vector<Text*> texts;
        std::vector<Texture*> textures;
        Sprite* bgSprite = nullptr;

        Texture* LoadTexture(const char* path);
        void SetupBackground(Game* game, const char* path);
        Button* CreateMenuButton(
            Game* game, Texture* texture,
            int framesX, int framesY,
            int normalFrame, int hoverStart, int hoverEnd,
            float width, float height,
            const std::string& name, float posY
        );
        Text* CreateMenuText(
            Game* game, const char* fontPath, int fontSize,
            const std::string& content, float scale,
            float posX, float posY
        );
        void RegisterMenuInputs(Game* game);
        void Cleanup();
    };
}