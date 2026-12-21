#pragma once

#include <SDL/SDL.h>
#include <SDL/SDL_mixer.h>
#include <GL/glew.h>
#include <GLM/gtc/matrix_transform.hpp>

#include "Setting.h"
#include "Shader.h"
#include "Quad.h"
#include "Input.h"

namespace Engine {
    enum class State {
        RUNNING,
        EXIT
    };

    enum class ScreenState {
        MAIN_MENU,
        IN_GAME,
        DEATH,
        WIN
    };

    class Game {
    public:
        explicit Game(Setting* setting);
        virtual ~Game();

        void SetBackgroundColor(int r, int g, int b);
        void Run();

        Setting* GetSetting() const { return setting; }
        Shader* GetDefaultSpriteShader() const { return defaultSpriteShader; }
        Shader* GetDefaultTextShader() const { return defaultTextShader; }
        Quad* GetDefaultQuad() const { return defaultQuad; }
        Input* GetInputManager() const { return inputManager; }

        void SetScreenState(ScreenState newState) { screenState = newState; }
        ScreenState GetScreenState() const { return screenState; }
        void SetState(State newState) { state = newState; }
        State GetState() const { return state; }

        float GetGameTime() const { return deltaTime; }
        unsigned int GetFrameRate() const { return currentFrameRate; }

    protected:
        Setting* setting = nullptr;
        State state = State::EXIT;
        ScreenState screenState = ScreenState::MAIN_MENU;

        unsigned int currentFrameRate = 0;
        glm::mat4 defaultProjection{ 1.0f };
        Shader* defaultSpriteShader = nullptr;
        Shader* defaultTextShader = nullptr;
        Quad* defaultQuad = nullptr;
        Input* inputManager = nullptr;

        glm::mat4 CreateDefaultProjection();
        Shader* CreateDefaultSpriteShader();
        Shader* CreateDefaultTextShader();

        virtual void Init() = 0;
        virtual void Update() = 0;
        virtual void Render() = 0;

    private:
        SDL_Window* window = nullptr;
        SDL_GLContext glContext = nullptr;

        float targetFrameTime = 0.0f;
        float deltaTime = 0.0f;
        unsigned int lastTime = 0;
        unsigned int duration = 0;
        unsigned int numFrame = 0;

        void InitInternal();
        void Cleanup();
        void GameLoop();
        void CalcDeltaTimeAndFramerate();
        void PollInput();
    };
}