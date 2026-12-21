#pragma once

#include "Game.h"
#include "Screen.h"
#include "Setting.h"
#include "Texture.h"
#include "Sprite.h"
#include "Music.h"
#include "Sound.h"
#include "Text.h"

#include <vector>
#include <GLM/glm.hpp>

namespace Engine {
    class InGame : public Screen {
    public:
        ~InGame() override;

        void Init(Game* game) override;
        void Update(Game* game) override;
        void Render(Game* game) override;

    private:
        // Owned textures for cleanup
        std::vector<Texture*> textures;

        // World objects
        std::vector<Sprite*> solidPlatforms;
        std::vector<glm::vec2> initialPlatformPositions;

        Sprite* backgroundSprite = nullptr;
        Sprite* monsterSprite = nullptr;
        Sprite* projectileSprite = nullptr;
        Sprite* goalSprite = nullptr; // previously Chara2

        // Debug bounding box dots
        Sprite* debugGoalDots[4] = { nullptr, nullptr, nullptr, nullptr };
        Sprite* debugProjDots[4] = { nullptr, nullptr, nullptr, nullptr };

        // Audio & UI
        Music* music = nullptr;
        Sound* jumpSound = nullptr;
        Sound* deathSound = nullptr;
        Text* fpsText = nullptr;

        // Gameplay state
        glm::vec2 initialMonsterPos{ 0.0f };
        glm::vec2 initialGoalPos{ 0.0f };
        glm::vec2 cameraPos{ -100.0f, 0.0f };

        float yVelocity = 0.0f;
        float gravity = 0.0f;
        bool isJumping = false;
        bool isProjectileActive = false;
        bool debug = false;

        // Helpers
        Texture* LoadTexture(const char* path);
        Sprite* CreatePlatformSprite(Texture* texture, Game* game, const glm::vec2& pos, float width, float height);
        void AddPyramid(Texture* texture, Game* game, const glm::vec2& start, int totalCount, float stepX, float stepY);
        void AddHorizontalRow(Texture* texture, Game* game, const glm::vec2& start, int count, float spacingX, float width, float height);
        bool IsCollidingWithPlatforms(Sprite* sprite) const;
        void ResetLevel();
        void UpdateCamera();
        void ApplyCameraOffset(const glm::vec2& offset);
        void UpdateDebugDots();
        void Cleanup();
    };
}