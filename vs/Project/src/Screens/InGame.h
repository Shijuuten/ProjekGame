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

    struct Projectile {
        Sprite* sprite = nullptr;
        int direction = 1;
        float spawnX = 0.0f;
    };

    struct Enemy {
        Sprite* sprite = nullptr;
        float minX = 0.0f;
        float maxX = 0.0f;
        float speed = 0.12f;
        int direction = 1; // 1 = kanan, -1 = kiri
        bool alive = true;
        glm::vec2 initialPos = glm::vec2(0.0f);
        float initialMinX = 0.0f;
        float initialMaxX = 0.0f;
    };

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

        Sprite* backgroundSprites[2] = { nullptr, nullptr };
        float bgScrollX = 0.0f;
        Sprite* monsterSprite = nullptr;
        Sprite* goalSprite = nullptr;
        Texture* projectileTexture = nullptr;
        std::vector<Projectile> projectiles;
        float attackCooldown = 0.0f;

        struct ParallaxLayer {
            Sprite* sprites[2] = { nullptr, nullptr };
            float scrollX = 0.0f;
            float factor = 0.2f;
        };

        ParallaxLayer bgLayers[3]; // 0: Awan, 1: Bukit, 2: Semak

        std::vector<Enemy> enemies;
        Texture* enemyIdle2Tex = nullptr;
        Texture* enemyMonsterTex = nullptr;

        void AddEnemy(Texture* tex, Game* game, const glm::vec2& pos, int xFrames, int yFrames,
            int animStart, int animEnd, float scale, float patrolRange, float speed);
        void UpdateEnemies(float dt);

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
        void SpawnProjectile(Game* game);
        void UpdateProjectiles(float dt);
        void Cleanup();
    };
}