#include "MenuScreen.h"
#include "Game.h"
#include "Setting.h"

using namespace Engine;

MenuScreen::~MenuScreen() {
    Cleanup();
}

void MenuScreen::Cleanup() {
    for (Button* b : buttons) delete b;
    buttons.clear();

    for (Text* t : texts) delete t;
    texts.clear();

    delete bgSprite;
    bgSprite = nullptr;

    for (Texture* tex : textures) delete tex;
    textures.clear();
}

Texture* MenuScreen::LoadTexture(const char* path) {
    Texture* tex = new Texture(path);
    textures.push_back(tex);
    return tex;
}

void MenuScreen::SetupBackground(Game* game, const char* path) {
    Setting* setting = game->GetSetting();
    Texture* bgTex = LoadTexture(path);
    bgSprite = new Sprite(bgTex, game->GetDefaultSpriteShader(), game->GetDefaultQuad());
    bgSprite->SetSize(static_cast<float>(setting->screenWidth), static_cast<float>(setting->screenHeight));
}

Button* MenuScreen::CreateMenuButton(
    Game* game, Texture* texture,
    int framesX, int framesY,
    int normalFrame, int hoverStart, int hoverEnd,
    float width, float height,
    const std::string& name, float posY
) {
    Setting* setting = game->GetSetting();

    Sprite* sprite = new Sprite(texture, game->GetDefaultSpriteShader(), game->GetDefaultQuad());
    sprite->SetNumXFrames(framesX);
    sprite->SetNumYFrames(framesY);
    sprite->AddAnimation("normal", normalFrame, normalFrame);
    sprite->AddAnimation("hover", hoverStart, hoverEnd);
    sprite->AddAnimation("press", hoverStart, hoverEnd);
    sprite->SetSize(width, height);
    sprite->SetAnimationDuration(200);

    Button* button = new Button(sprite, name);
    float posX = (static_cast<float>(setting->screenWidth) / 2.0f) - (sprite->GetScaleWidth() / 2.0f);
    button->SetPosition(posX, posY);
    buttons.push_back(button);
    return button;
}

Text* MenuScreen::CreateMenuText(
    Game* game, const char* fontPath, int fontSize,
    const std::string& content, float scale,
    float posX, float posY
) {
    Text* text = new Text(fontPath, fontSize, game->GetDefaultTextShader());
    text->SetText(content);
    text->SetScale(scale);
    text->SetPosition(posX, posY);
    text->SetColor(250, 249, 246);
    texts.push_back(text);
    return text;
}

void MenuScreen::RegisterMenuInputs(Game* game) {
    Input* input = game->GetInputManager();
    input->AddInputMapping("next", SDLK_DOWN);
    input->AddInputMapping("prev", SDLK_UP);
    input->AddInputMapping("press", SDLK_RETURN);
}

void MenuScreen::Update(Game* game) {
    game->SetBackgroundColor(0, 0, 0);
    Input* input = game->GetInputManager();

    if (!buttons.empty()) {
        if (input->IsKeyReleased("next")) {
            buttons[currentButtonIndex]->SetButtonState(ButtonState::NORMAL);
            if (currentButtonIndex < static_cast<int>(buttons.size()) - 1) {
                ++currentButtonIndex;
            }
            buttons[currentButtonIndex]->SetButtonState(ButtonState::HOVER);
        }

        if (input->IsKeyReleased("prev")) {
            buttons[currentButtonIndex]->SetButtonState(ButtonState::NORMAL);
            if (currentButtonIndex > 0) {
                --currentButtonIndex;
            }
            buttons[currentButtonIndex]->SetButtonState(ButtonState::HOVER);
        }

        if (input->IsKeyReleased("press")) {
            Button* active = buttons[currentButtonIndex];
            active->SetButtonState(ButtonState::PRESS);

            if (active->GetButtonName() == "play") {
                game->SetScreenState(ScreenState::IN_GAME);
            }
            else if (active->GetButtonName() == "exit") {
                game->SetState(State::EXIT);
            }
        }
    }

    float dt = game->GetGameTime();
    for (Button* b : buttons) {
        b->Update(dt);
    }
}

void MenuScreen::Render(Game* game) {
    if (bgSprite) bgSprite->Draw();
    for (Button* b : buttons) b->Draw();
    for (Text* t : texts) t->Draw();
}