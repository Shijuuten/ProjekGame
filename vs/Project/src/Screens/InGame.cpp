#include "InGame.h"
#include "Game.h"
#include "Setting.h"
#include <cmath>
#include <string>

using namespace Engine;

InGame::~InGame() {
    Cleanup();
}

void InGame::Cleanup() {
    for (Sprite* s : solidPlatforms) delete s;
    solidPlatforms.clear();
    initialPlatformPositions.clear();

    for (int layer = 0; layer < 3; ++layer) {
        for (int i = 0; i < 2; ++i) {
            delete bgLayers[layer].sprites[i];
            bgLayers[layer].sprites[i] = nullptr;
        }
    }

    delete monsterSprite;
    monsterSprite = nullptr;

    for (Enemy& e : enemies) {
        delete e.sprite;
    }
    enemies.clear();
    enemyIdle2Tex = nullptr;   // dimiliki oleh vector `textures`
    enemyMonsterTex = nullptr; // dimiliki oleh vector `textures`

    for (Projectile& p : projectiles) {
        delete p.sprite;
    }
    projectiles.clear();
    projectileTexture = nullptr; // dimiliki oleh vector `textures`

    delete goalSprite;
    goalSprite = nullptr;

    for (int i = 0; i < 4; ++i) {
        delete debugGoalDots[i]; debugGoalDots[i] = nullptr;
        delete debugProjDots[i]; debugProjDots[i] = nullptr;
    }

    for (Texture* t : textures) delete t;
    textures.clear();

    delete music;      music = nullptr;
    delete jumpSound;  jumpSound = nullptr;
    delete deathSound; deathSound = nullptr;
    delete fpsText;    fpsText = nullptr;
}

Texture* InGame::LoadTexture(const char* path) {
    Texture* tex = new Texture(path);
    textures.push_back(tex);
    return tex;
}

Sprite* InGame::CreatePlatformSprite(Texture* texture, Game* game, const glm::vec2& pos, float width, float height) {
    Sprite* sprite = new Sprite(texture, game->GetDefaultSpriteShader(), game->GetDefaultQuad());
    sprite->SetPosition(pos.x, pos.y);
    sprite->SetSize(width, height);
    sprite->SetBoundingBoxSize(
        sprite->GetScaleWidth() - (16.0f * sprite->GetScale()),
        sprite->GetScaleHeight()
    );
    solidPlatforms.push_back(sprite);
    initialPlatformPositions.push_back(pos);
    return sprite;
}

void InGame::AddPyramid(Texture* texture, Game* game, const glm::vec2& start, int totalCount, float stepX, float stepY) {
    int itemsPerRow = 1;
    int created = 0;
    for (int row = 0; created < totalCount; ++row) {
        for (int i = 0; i < itemsPerRow && created < totalCount; ++i) {
            glm::vec2 pos(start.x + (i * stepX), start.y + ((7 - row) * stepY));
            CreatePlatformSprite(texture, game, pos, 64.0f, 64.0f);
            ++created;
        }
        ++itemsPerRow;
    }
}

void InGame::AddHorizontalRow(Texture* texture, Game* game, const glm::vec2& start, int count, float spacingX, float width, float height) {
    for (int i = 0; i < count; ++i) {
        glm::vec2 pos(start.x + (i * spacingX), start.y);
        CreatePlatformSprite(texture, game, pos, width, height);
    }
}

bool InGame::IsCollidingWithPlatforms(Sprite* sprite) const {
    BoundingBox* targetBB = sprite->GetBoundingBox();
    for (Sprite* s : solidPlatforms) {
        if (s->GetBoundingBox()->CollideWith(targetBB)) {
            return true;
        }
    }
    return false;
}

void InGame::ResetLevel() {
    monsterSprite->SetPosition(initialMonsterPos.x, initialMonsterPos.y);
    goalSprite->SetPosition(initialGoalPos.x, initialGoalPos.y);
    yVelocity = 0.0f;
    isJumping = false;

    for (int layer = 0; layer < 3; ++layer) {
        bgLayers[layer].scrollX = 0.0f;
    }

    for (Enemy& e : enemies) {
        e.alive = true;
        e.direction = 1;
        e.minX = e.initialMinX;
        e.maxX = e.initialMaxX;
        e.sprite->SetPosition(e.initialPos.x, e.initialPos.y);
        e.sprite->SetFlipHorizontal(false);
    }

    for (Projectile& p : projectiles) {
        delete p.sprite;
    }
    projectiles.clear();
    attackCooldown = 0.0f;

    for (size_t i = 0; i < solidPlatforms.size(); ++i) {
        solidPlatforms[i]->SetPosition(initialPlatformPositions[i].x, initialPlatformPositions[i].y);
    }
}

void InGame::Init(Game* game) {
    Cleanup();

    // Load shared platform textures once
    Texture* pillarTex = LoadTexture("assets/images/platNaik.png");
    Texture* upperTex = LoadTexture("assets/images/platAtas.png");
    Texture* groundTex = LoadTexture("assets/images/TilesAtas.png");

    // Pillar & pyramids
    AddPyramid(pillarTex, game, glm::vec2(2500.0f, -191.0f), 10, -300.0f, 64.0f); // pillar
    AddPyramid(pillarTex, game, glm::vec2(7440.0f, -191.0f), 10, -64.0f, 64.0f);  // left falling pyramid
    AddPyramid(pillarTex, game, glm::vec2(7650.0f, -191.0f), 10, 64.0f, 64.0f);   // right falling pyramid
    AddPyramid(pillarTex, game, glm::vec2(6700.0f, -191.0f), 10, 64.0f, 64.0f);   // right pyramid
    AddPyramid(pillarTex, game, glm::vec2(6500.0f, -191.0f), 10, -64.0f, 64.0f);  // left pyramid
    AddPyramid(pillarTex, game, glm::vec2(9800.0f, 0.0f), 28, -64.0f, 64.0f);     // ending pyramid

    // Upper path
    AddHorizontalRow(upperTex, game, glm::vec2(2750.0f, 450.0f), 10, 120.0f, 64.0f, 64.0f);
    AddHorizontalRow(upperTex, game, glm::vec2(4150.0f, 550.0f), 18, 64.0f, 64.0f, 64.0f);
    AddHorizontalRow(upperTex, game, glm::vec2(5350.0f, 400.0f), 9, 115.0f, 64.0f, 64.0f);

    // Lower ground path
    AddHorizontalRow(groundTex, game, glm::vec2(3.0f, 1.0f), 25, 150.0f, 150.0f, 64.0f);
    AddHorizontalRow(groundTex, game, glm::vec2(3900.0f, 1.0f), 8, 150.0f, 150.0f, 64.0f);
    AddHorizontalRow(groundTex, game, glm::vec2(5250.0f, 1.0f), 15, 150.0f, 150.0f, 64.0f);
    AddHorizontalRow(groundTex, game, glm::vec2(7650.0f, 1.0f), 27, 150.0f, 150.0f, 64.0f);

    // Parallax Background (3 layers)
    const char* bgPaths[3] = {
        "assets/images/BGCloud.png",      // Ganti ke "assets/images/bg.png" jika ingin langit terang
        "assets/images/Layer_Tengah.png",
        "assets/images/Layer_Depan.png"
    };
    const float bgFactors[3] = { 0.15f, 0.35f, 0.6f }; // makin depan, makin cepat

    for (int layer = 0; layer < 3; ++layer) {
        Texture* bgTex = LoadTexture(bgPaths[layer]);
        bgLayers[layer].factor = bgFactors[layer];
        bgLayers[layer].scrollX = 0.0f;
        for (int i = 0; i < 2; ++i) {
            bgLayers[layer].sprites[i] = new Sprite(bgTex, game->GetDefaultSpriteShader(), game->GetDefaultQuad());
            bgLayers[layer].sprites[i]->SetSize(1920.0f, 1080.0f);
            bgLayers[layer].sprites[i]->SetPosition(i * 1920.0f, 0.0f);
        }
    }

    // Player (monsterSprite)
    Texture* monsterTex = LoadTexture("assets/images/Chicken.png");
    monsterSprite = new Sprite(monsterTex, game->GetDefaultSpriteShader(), game->GetDefaultQuad());
    monsterSprite->SetPosition(0.0f, 66.0f);
    monsterSprite->SetNumXFrames(4);
    monsterSprite->SetNumYFrames(4);
    monsterSprite->SetAnimationDuration(70);
    monsterSprite->SetScale(2.0f);
    monsterSprite->AddAnimation("attack", 13, 14);
    monsterSprite->AddAnimation("idle", 6, 11);
    monsterSprite->AddAnimation("run", 0, 3);
    monsterSprite->AddAnimation("die", 0, 14);
    initialMonsterPos = monsterSprite->GetPosition();

    // Projectile texture (sprite dibuat dinamis saat menembak)
    projectileTexture = LoadTexture("assets/images/Flamme.png");
    attackCooldown = 0.0f;

    // Enemies
    enemyIdle2Tex = LoadTexture("assets/images/idle2.png");
    enemyMonsterTex = LoadTexture("assets/images/monster.png");

    // AddEnemy(tex, game, pos, xFrames, yFrames, animStart, animEnd, scale, patrolRange, speed)
    AddEnemy(enemyMonsterTex, game, glm::vec2(900.0f, 66.0f), 6, 3, 6, 11, 2.0f, 250.0f, 0.10f);
    AddEnemy(enemyIdle2Tex, game, glm::vec2(1700.0f, 66.0f), 5, 2, 0, 0, 2.0f, 300.0f, 0.14f);
    AddEnemy(enemyMonsterTex, game, glm::vec2(4300.0f, 614.0f), 6, 3, 6, 11, 2.0f, 250.0f, 0.10f);
    AddEnemy(enemyIdle2Tex, game, glm::vec2(5600.0f, 464.0f), 5, 2, 0, 0, 2.0f, 200.0f, 0.14f);

    // Win goal building
    Texture* goalTex = LoadTexture("assets/images/building.png");
    goalSprite = new Sprite(goalTex, game->GetDefaultSpriteShader(), game->GetDefaultQuad());
    goalSprite->SetNumXFrames(5);
    goalSprite->SetNumYFrames(2);
    goalSprite->AddAnimation("idle", 4, 4);
    goalSprite->AddAnimation("walk", 5, 5);
    goalSprite->PlayAnim("idle");
    goalSprite->SetPosition(10900.0f, -20.0f);
    goalSprite->SetFlipHorizontal(true);
    goalSprite->SetSize(1800.0f, 1800.0f);
    goalSprite->SetAnimationDuration(90);
    goalSprite->SetBoundingBoxSize(
        goalSprite->GetScaleWidth() - 150.0f,
        goalSprite->GetScaleHeight() - 300.0f
    );
    initialGoalPos = goalSprite->GetPosition();

    // Debug dots
    Texture* dotTex = LoadTexture("assets/images/dot.png");
    for (int i = 0; i < 4; ++i) {
        debugGoalDots[i] = new Sprite(dotTex, game->GetDefaultSpriteShader(), game->GetDefaultQuad());
        debugProjDots[i] = new Sprite(dotTex, game->GetDefaultSpriteShader(), game->GetDefaultQuad());
    }

    // Input mappings
    Input* input = game->GetInputManager();
    input->AddInputMapping("Run Right", SDLK_RIGHT);
    input->AddInputMapping("Run Left", SDLK_LEFT);
    input->AddInputMapping("Jump", SDLK_w);
    input->AddInputMapping("Attack", SDLK_x);
    input->AddInputMapping("Quit", SDLK_ESCAPE);
    input->AddInputMapping("Run Right", SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
    input->AddInputMapping("Run Left", SDL_CONTROLLER_BUTTON_DPAD_LEFT);
    input->AddInputMapping("Jump", SDL_CONTROLLER_BUTTON_A);
    input->AddInputMapping("Attack", SDL_CONTROLLER_BUTTON_X);
    input->AddInputMapping("Quit", SDL_CONTROLLER_BUTTON_Y);

    // Camera
    cameraPos = glm::vec2(-100.0f, 0.0f);

    // Audio
    music = new Music("assets/audio/Music.ogg");
    music->SetVolume(30);
    music->Play(true);

    jumpSound = new Sound("assets/audio/jump.wav");
    jumpSound->SetVolume(40);

    deathSound = new Sound("assets/audio/Mine.wav");
    deathSound->SetVolume(100);

    // UI text
    fpsText = new Text("assets/fonts/lucon.ttf", 24, game->GetDefaultTextShader());
    fpsText->SetScale(1.0f);
    fpsText->SetColor(255, 255, 255);
    fpsText->SetPosition(0.0f, 1080.0f - (fpsText->GetFontSize() * fpsText->GetScale()));

    game->SetBackgroundColor(0, 0, 0);
    debug = false;
}

void InGame::SpawnProjectile(Game* game) {
    if (!projectileTexture || !monsterSprite) {
        return;
    }

    Sprite* sprite = new Sprite(projectileTexture, game->GetDefaultSpriteShader(), game->GetDefaultQuad());
    glm::vec2 mPos = monsterSprite->GetPosition();
    int direction = monsterSprite->IsFlipHorizontal() ? -1 : 1;

    sprite->SetPosition(mPos.x, mPos.y);
    sprite->SetNumXFrames(6);
    sprite->SetNumYFrames(1);
    sprite->SetAnimationDuration(90);
    sprite->SetScale(5.0f);
    sprite->SetFlipHorizontal(direction < 0);
    sprite->AddAnimation("Idle-1", 0, 5);
    sprite->PlayAnim("Idle-1");
    sprite->SetBoundingBoxSize(
        sprite->GetScaleWidth() - (25.0f * sprite->GetScale()),
        sprite->GetScaleHeight() - (10.0f * sprite->GetScale())
    );

    projectiles.push_back({ sprite, direction, mPos.x });
}

void InGame::UpdateProjectiles(float dt) {
    constexpr float projectileSpeed = 0.5f;
    constexpr float maxRange = 1000.0f;

    for (auto it = projectiles.begin(); it != projectiles.end(); ) {
        glm::vec2 pPos = it->sprite->GetPosition();
        pPos.x += projectileSpeed * it->direction * dt;
        it->sprite->SetPosition(pPos.x, pPos.y);
        it->sprite->Update(dt);

        if (std::abs(pPos.x - it->spawnX) > maxRange) {
            delete it->sprite;
            it = projectiles.erase(it);
        }
        else {
            ++it;
        }
    }
}

void InGame::AddEnemy(Texture* tex, Game* game, const glm::vec2& pos, int xFrames, int yFrames,
    int animStart, int animEnd, float scale, float patrolRange, float speed) {
    Sprite* sprite = new Sprite(tex, game->GetDefaultSpriteShader(), game->GetDefaultQuad());
    sprite->SetPosition(pos.x, pos.y);
    sprite->SetNumXFrames(xFrames);
    sprite->SetNumYFrames(yFrames);
    sprite->SetAnimationDuration(120);
    sprite->SetScale(scale);
    sprite->AddAnimation("walk", animStart, animEnd);
    sprite->PlayAnim("walk");

    Enemy e;
    e.sprite = sprite;
    e.minX = pos.x - patrolRange;
    e.maxX = pos.x + patrolRange;
    e.speed = speed;
    e.direction = 1;
    e.alive = true;
    e.initialPos = pos;
    e.initialMinX = e.minX;
    e.initialMaxX = e.maxX;

    enemies.push_back(e);
}

void InGame::UpdateEnemies(float dt) {
    for (Enemy& e : enemies) {
        if (!e.alive) continue;

        glm::vec2 pos = e.sprite->GetPosition();
        pos.x += e.speed * e.direction * dt;

        if (pos.x <= e.minX) {
            pos.x = e.minX;
            e.direction = 1;
            e.sprite->SetFlipHorizontal(false);
        }
        else if (pos.x >= e.maxX) {
            pos.x = e.maxX;
            e.direction = -1;
            e.sprite->SetFlipHorizontal(true);
        }

        e.sprite->SetPosition(pos.x, pos.y);
        e.sprite->Update(dt);
    }
}

void InGame::UpdateCamera() {
    glm::vec2 monsterPos = monsterSprite->GetPosition();
    constexpr float screenWidth = 1920.0f;
    constexpr float levelWidth = 2000.0f;

    cameraPos.x = monsterPos.x - (screenWidth / 2.0f) + (monsterSprite->GetScaleWidth() / 2.0f);

    if (cameraPos.x < 0.0f) cameraPos.x = 0.0f;
    if (cameraPos.y < 0.0f) cameraPos.y = 0.0f;
    if (cameraPos.x > levelWidth - screenWidth) cameraPos.x = levelWidth - screenWidth;
}

void InGame::ApplyCameraOffset(const glm::vec2& offset) {
    constexpr float bgWidth = 1920.0f;
    for (int layer = 0; layer < 3; ++layer) {
        ParallaxLayer& l = bgLayers[layer];
        l.scrollX += offset.x * l.factor;
        l.scrollX = std::fmod(l.scrollX, bgWidth);
        if (l.scrollX > 0.0f) {
            l.scrollX -= bgWidth;
        }
        l.sprites[0]->SetPosition(l.scrollX, 0.0f);
        l.sprites[1]->SetPosition(l.scrollX + bgWidth, 0.0f);
    }

    for (Sprite* s : solidPlatforms) {
        glm::vec2 pos = s->GetPosition();
        s->SetPosition(pos.x + offset.x, pos.y + offset.y);
    }

    glm::vec2 mPos = monsterSprite->GetPosition();
    monsterSprite->SetPosition(mPos.x + offset.x, mPos.y + offset.y);

    for (Enemy& e : enemies) {
        glm::vec2 ePos = e.sprite->GetPosition();
        e.sprite->SetPosition(ePos.x + offset.x, ePos.y + offset.y);
        e.minX += offset.x;
        e.maxX += offset.x;
    }

    for (Projectile& p : projectiles) {
        glm::vec2 pPos = p.sprite->GetPosition();
        p.sprite->SetPosition(pPos.x + offset.x, pPos.y + offset.y);
        p.spawnX += offset.x;
    }

    glm::vec2 gPos = goalSprite->GetPosition();
    goalSprite->SetPosition(gPos.x + offset.x, gPos.y + offset.y);
}

void InGame::UpdateDebugDots() {
    BoundingBox* goalBB = goalSprite->GetBoundingBox();

    for (int i = 0; i < 4; ++i) {
        debugGoalDots[i]->SetPosition(
            goalBB->GetVertices()[i].x - (0.5f * debugGoalDots[i]->GetScaleWidth()),
            goalBB->GetVertices()[i].y - (0.5f * debugGoalDots[i]->GetScaleHeight())
        );
    }

    if (!projectiles.empty()) {
        BoundingBox* projBB = projectiles.front().sprite->GetBoundingBox();
        for (int i = 0; i < 4; ++i) {
            debugProjDots[i]->SetPosition(
                projBB->GetVertices()[i].x - (0.5f * debugProjDots[i]->GetScaleWidth()),
                projBB->GetVertices()[i].y - (0.5f * debugProjDots[i]->GetScaleHeight())
            );
        }
    }
}

void InGame::Update(Game* game) {
    Input* input = game->GetInputManager();
    float dt = game->GetGameTime();

    if (input->IsKeyReleased("Quit")) {
        game->SetState(State::EXIT);
        return;
    }

    fpsText->SetText(
        "[FPS = " + std::to_string(game->GetFrameRate()) +
        "] Right-Left-Up-X to Move, Jump, Attack"
    );

    monsterSprite->PlayAnim("idle");

    // Horizontal movement & collision
    glm::vec2 oldPos = monsterSprite->GetPosition();
    float x = oldPos.x;
    float y = oldPos.y;

    if (input->IsKeyPressed("Run Right")) {
        monsterSprite->PlayAnim("run");
        x += 0.55f * dt;
        monsterSprite->SetFlipHorizontal(false);
    }
    if (input->IsKeyPressed("Run Left")) {
        monsterSprite->PlayAnim("run");
        x -= 0.55f * dt;
        monsterSprite->SetFlipHorizontal(true);
    }

    // Batasi karakter agar tidak keluar dari sisi kiri layar
    if (x < 0.0f) {
        x = 0.0f;
    }

    monsterSprite->SetPosition(x, y);
    if (IsCollidingWithPlatforms(monsterSprite)) {
        x = oldPos.x;
        monsterSprite->SetPosition(x, y);
    }

    // Jump & vertical movement
    float ratio = dt / 16.7f;
    gravity = 0.12f * ratio;

    if (input->IsKeyPressed("Jump") && !isJumping) {
        yVelocity = 1.8f;
        isJumping = true;
        jumpSound->Play(false);
    }

    if (y > 0.0f) {
        yVelocity -= gravity;
    }
    else if (y < 0.0f) {
        isJumping = false;
        yVelocity = 0.0f;
        y = 0.0f;
    }

    y += yVelocity * dt;
    monsterSprite->SetPosition(x, y);
    if (IsCollidingWithPlatforms(monsterSprite)) {
        y = oldPos.y;
        monsterSprite->SetPosition(x, y);
        yVelocity = 0.0f;
        isJumping = false;
    }

    // Attack / projectile
    if (attackCooldown > 0.0f) {
        attackCooldown -= dt;
    }

    if (input->IsKeyPressed("Attack")) {
        monsterSprite->PlayAnim("attack");
        if (attackCooldown <= 0.0f) {
            SpawnProjectile(game);
            attackCooldown = 600.0f; // jeda 0,6 detik agar tidak menumpuk
        }
    }

    UpdateProjectiles(dt);
    UpdateEnemies(dt);

    // Tabrakan proyektil dengan musuh
    for (auto it = projectiles.begin(); it != projectiles.end(); ) {
        bool hitEnemy = false;
        BoundingBox* pBB = it->sprite->GetBoundingBox();

        for (Enemy& e : enemies) {
            if (!e.alive) continue;
            if (pBB->CollideWith(e.sprite->GetBoundingBox())) {
                e.alive = false;
                hitEnemy = true;
                break;
            }
        }

        if (hitEnemy) {
            delete it->sprite;
            it = projectiles.erase(it);
        }
        else {
            ++it;
        }
    }

    // Tabrakan pemain dengan musuh
    bool hitByEnemy = false;
    BoundingBox* mBB = monsterSprite->GetBoundingBox();
    for (const Enemy& e : enemies) {
        if (e.alive && mBB->CollideWith(e.sprite->GetBoundingBox())) {
            hitByEnemy = true;
            break;
        }
    }

    // Win / death check
    bool hitGoal = mBB->CollideWith(goalSprite->GetBoundingBox());
    bool fellOut = (y <= 0.0f);

    if (hitGoal || fellOut || hitByEnemy) {
        if (hitGoal) {
            ResetLevel();
            game->SetScreenState(ScreenState::WIN);
            return;
        }
        else {
            deathSound->Play(false);
            ResetLevel();
            game->SetScreenState(ScreenState::DEATH);
            return;
        }
    }

    monsterSprite->Update(dt);
    UpdateCamera();
    ApplyCameraOffset(-cameraPos);

    if (debug) {
        UpdateDebugDots();
    }
}

void InGame::Render(Game* game) {
    for (int layer = 0; layer < 3; ++layer) {
        for (int i = 0; i < 2; ++i) {
            bgLayers[layer].sprites[i]->Draw();
        }
    }

    fpsText->Draw();

    for (Sprite* s : solidPlatforms) {
        s->Draw();
    }

    for (const Enemy& e : enemies) {
        if (e.alive) {
            e.sprite->Draw();
        }
    }

    monsterSprite->Draw();

    for (const Projectile& p : projectiles) {
        p.sprite->Draw();
    }

    goalSprite->Draw();

    if (debug) {
        for (int i = 0; i < 4; ++i) {
            debugGoalDots[i]->Draw();
            debugProjDots[i]->Draw();
        }
    }
}