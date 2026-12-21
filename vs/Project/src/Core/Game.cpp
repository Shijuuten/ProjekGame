#include "Game.h"

#include <iostream>
#include <stdexcept>
#include <string>

using namespace Engine;

Game::Game(Setting* setting) : setting(setting) {}

Game::~Game() {
    Cleanup();
}

void Game::SetBackgroundColor(int r, int g, int b) {
    glClearColor(r / 255.0f, g / 255.0f, b / 255.0f, 1.0f);
}

void Game::Run() {
    InitInternal();
    Init();
    GameLoop();
    Cleanup();
}

glm::mat4 Game::CreateDefaultProjection() {
    return glm::ortho(
        0.0f, static_cast<GLfloat>(setting->screenWidth),
        0.0f, static_cast<GLfloat>(setting->screenHeight),
        -1.0f, 1.0f
    );
}

Shader* Game::CreateDefaultSpriteShader() {
    Shader* shader = new Shader("Shaders/sprite.vert", "Shaders/sprite.frag");
    shader->Use();
    shader->setMat4(defaultProjection, "projection");
    return shader;
}

Shader* Game::CreateDefaultTextShader() {
    Shader* shader = new Shader("Shaders/text.vert", "Shaders/text.frag");
    shader->Use();
    shader->setMat4(defaultProjection, "projection");
    return shader;
}

void Game::InitInternal() {
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        throw std::runtime_error(std::string("Failed to initialize SDL: ") + SDL_GetError());
    }

    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    if (setting->targetFrameRate > 0) {
        targetFrameTime = 1000.0f / setting->targetFrameRate;
    }

    Uint32 flags = SDL_WINDOW_OPENGL;
    if (setting->windowFlag == WindowFlag::EXCLUSIVE_FULLSCREEN) {
        flags |= SDL_WINDOW_FULLSCREEN;
    }
    else if (setting->windowFlag == WindowFlag::FULLSCREEN) {
        flags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
    }
    else if (setting->windowFlag == WindowFlag::BORDERLESS) {
        flags |= SDL_WINDOW_BORDERLESS;
    }

    window = SDL_CreateWindow(
        setting->windowTitle.c_str(),
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        setting->screenWidth, setting->screenHeight,
        flags
    );
    if (!window) {
        throw std::runtime_error(std::string("Failed to create window: ") + SDL_GetError());
    }

    SDL_GetWindowSize(window, &setting->screenWidth, &setting->screenHeight);

    glContext = SDL_GL_CreateContext(window);
    if (!glContext) {
        throw std::runtime_error(std::string("Failed to setup OpenGL context: ") + SDL_GetError());
    }

    if (glewInit() != GLEW_OK) {
        throw std::runtime_error("Failed to setup OpenGL extension (GLEW).");
    }

    SDL_GL_SetSwapInterval(setting->vsync);

    int audioFlags = MIX_INIT_MP3 | MIX_INIT_FLAC | MIX_INIT_OGG;
    if ((Mix_Init(audioFlags) & audioFlags) != audioFlags) {
        throw std::runtime_error(std::string("Unable to initialize mixer: ") + Mix_GetError());
    }

    constexpr int audioRate = 22050;
    constexpr Uint16 audioFormat = AUDIO_S16SYS;
    constexpr int audioChannels = 2;
    constexpr int audioBuffers = 4096;
    if (Mix_OpenAudio(audioRate, audioFormat, audioChannels, audioBuffers) != 0) {
        throw std::runtime_error(std::string("Unable to initialize audio: ") + Mix_GetError());
    }

    defaultProjection = CreateDefaultProjection();
    defaultSpriteShader = CreateDefaultSpriteShader();
    defaultTextShader = CreateDefaultTextShader();
    defaultQuad = new Quad();
    inputManager = new Input();
}

void Game::Cleanup() {
    delete inputManager;
    inputManager = nullptr;

    delete defaultQuad;
    defaultQuad = nullptr;

    delete defaultSpriteShader;
    defaultSpriteShader = nullptr;

    delete defaultTextShader;
    defaultTextShader = nullptr;

    if (glContext) {
        SDL_GL_DeleteContext(glContext);
        glContext = nullptr;
    }

    if (window) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }

    Mix_CloseAudio();
    Mix_Quit();
    SDL_Quit();
}

void Game::GameLoop() {
    state = State::RUNNING;
    lastTime = SDL_GetTicks();

    while (state == State::RUNNING) {
        PollInput();
        Update();

        glViewport(0, 0, setting->screenWidth, setting->screenHeight);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        Render();

        SDL_GL_SwapWindow(window);

        if (targetFrameTime > 0.0f) {
            SDL_Delay(static_cast<Uint32>(targetFrameTime));
        }

        CalcDeltaTimeAndFramerate();
    }
}

void Game::CalcDeltaTimeAndFramerate() {
    unsigned int time = SDL_GetTicks();
    unsigned int delta = time - lastTime;
    lastTime = time;

    if (duration >= 1000) {
        currentFrameRate = numFrame;
        numFrame = 0;
        duration = 0;
        std::cout << "FPS: " << currentFrameRate << std::endl;
    }

    numFrame++;
    duration += delta;
    deltaTime = delta * setting->timeScale;
}

void Game::PollInput() {
    SDL_Event evt;
    inputManager->Reset();

    while (SDL_PollEvent(&evt)) {
        switch (evt.type) {
        case SDL_QUIT:
            state = State::EXIT;
            break;
        case SDL_MOUSEMOTION:
            inputManager->SetMouseCoords(static_cast<float>(evt.motion.x), static_cast<float>(evt.motion.y));
            break;
        case SDL_KEYDOWN:
            inputManager->PressKey(evt.key.keysym.sym);
            break;
        case SDL_KEYUP:
            inputManager->ReleaseKey(evt.key.keysym.sym);
            break;
        case SDL_MOUSEBUTTONDOWN:
            inputManager->PressKey(evt.button.button);
            break;
        case SDL_MOUSEBUTTONUP:
            inputManager->ReleaseKey(evt.button.button);
            break;
        case SDL_CONTROLLERDEVICEADDED:
            inputManager->OpenGameController();
            break;
        case SDL_CONTROLLERDEVICEREMOVED:
            inputManager->CloseGameController();
            break;
        case SDL_CONTROLLERBUTTONDOWN:
            inputManager->PressKey(evt.cbutton.button);
            break;
        case SDL_CONTROLLERBUTTONUP:
            inputManager->ReleaseKey(evt.cbutton.button);
            break;
        }
    }
}