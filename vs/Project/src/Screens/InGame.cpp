#include "InGame.h"

#include <string>

using namespace Engine;

InGame::~InGame() {
    Cleanup();
}

void InGame::Cleanup() {
    for (Sprite* s : solidPlatforms) delete s;
    solidPlatforms.clear();
    initialPlatformPositions.clear();

    delete backgroundSprite; backgroundSprite = nullptr;
    delete monsterSprite;    monsterSprite = nullptr;
    delete projectileSprite; projectileSprite = nullptr;
    delete goalSprite;       goalSprite = nullptr;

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
    isProjectileActive = false;
    projectileSprite->SetPosition(-100.0f, -100.0f);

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
    AddPyramid(pillarTex, game, glm::vec2(7440.0f, -191.0f), 10, -64.0f, 64.0f); // left falling pyramid
    AddPyramid(pillarTex, game, glm::vec2(7650.0f, -191.0f), 10, 64.0f, 64.0f); // right falling pyramid
    AddPyramid(pillarTex, game, glm::vec2(6700.0f, -191.0f), 10, 64.0f, 64.0f); // right pyramid
    AddPyramid(pillarTex, game, glm::vec2(6500.0f, -191.0f), 10, -64.0f, 64.0f); // left pyramid
    AddPyramid(pillarTex, game, glm::vec2(9800.0f, 0.0f), 28, -64.0f, 64.0f); // ending pyramid

    // Upper path
    AddHorizontalRow(upperTex, game, glm::vec2(2750.0f, 450.0f), 10, 120.0f, 64.0f, 64.0f);
    AddHorizontalRow(upperTex, game, glm::vec2(4150.0f, 550.0f), 18, 64.0f, 64.0f, 64.0f);
    AddHorizontalRow(upperTex, game, glm::vec2(5350.0f, 400.0f), 9, 115.0f, 64.0f, 64.0f);

    // Lower ground path
    AddHorizontalRow(groundTex, game, glm::vec2(3.0f, 1.0f), 25, 150.0f, 150.0f, 64.0f);
    AddHorizontalRow(groundTex, game, glm::vec2(3900.0f, 1.0f), 8, 150.0f, 150.0f, 64.0f);
    AddHorizontalRow(groundTex, game, glm::vec2(5250.0f, 1.0f), 15, 150.0f, 150.0f, 64.0f);
    AddHorizontalRow(groundTex, game, glm::vec2(7650.0f, 1.0f), 27, 150.0f, 150.0f, 64.0f);

    // Background
    Texture* bgTex = LoadTexture("assets/images/BGCloud.png");
    backgroundSprite = new Sprite(bgTex, game->GetDefaultSpriteShader(), game->GetDefaultQuad());
    backgroundSprite->SetSize(1920.0f, 1080.0f);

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

    // Projectile
    Texture* projTex = LoadTexture("assets/images/Flamme.png");
    projectileSprite = new Sprite(projTex, game->GetDefaultSpriteShader(), game->GetDefaultQuad());
    projectileSprite->SetPosition(100.0f, 5.0f);
    projectileSprite->SetNumXFrames(6);
    projectileSprite->SetNumYFrames(1);
    projectileSprite->SetAnimationDuration(90);
    projectileSprite->SetScale(5.0f);
    projectileSprite->AddAnimation("Idle-1", 0, 5);
    projectileSprite->SetBoundingBoxSize(
        projectileSprite->GetScaleWidth() - (25.0f * projectileSprite->GetScale()),
        projectileSprite->GetScaleHeight() - (10.0f * projectileSprite->GetScale())
    );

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
    music->SetVolume(50);
    music->Play(true);

    jumpSound = new Sound("assets/audio/jump.wav");
    jumpSound->SetVolume(40);

    deathSound = new Sound("assets/audio/Mine.wav");
    deathSound->SetVolume(40);

    // UI text
    fpsText = new Text("assets/fonts/lucon.ttf", 24, game->GetDefaultTextShader());
    fpsText->SetScale(1.0f);
    fpsText->SetColor(255, 255, 255);
    fpsText->SetPosition(0.0f, 1080.0f - (fpsText->GetFontSize() * fpsText->GetScale()));

    game->SetBackgroundColor(0, 0, 0);
    debug = false;
    isProjectileActive = false;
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
    backgroundSprite->SetPosition(offset.x, offset.y);

    for (Sprite* s : solidPlatforms) {
        glm::vec2 pos = s->GetPosition();
        s->SetPosition(pos.x + offset.x, pos.y + offset.y);
    }

    glm::vec2 mPos = monsterSprite->GetPosition();
    monsterSprite->SetPosition(mPos.x + offset.x, mPos.y + offset.y);

    glm::vec2 pPos = projectileSprite->GetPosition();
    projectileSprite->SetPosition(pPos.x + offset.x, pPos.y + offset.y);

    glm::vec2 gPos = goalSprite->GetPosition();
    goalSprite->SetPosition(gPos.x + offset.x, gPos.y + offset.y);
}

void InGame::UpdateDebugDots() {
    BoundingBox* goalBB = goalSprite->GetBoundingBox();
    BoundingBox* projBB = projectileSprite->GetBoundingBox();

    for (int i = 0; i < 4; ++i) {
        debugGoalDots[i]->SetPosition(
            goalBB->GetVertices()[i].x - (0.5f * debugGoalDots[i]->GetScaleWidth()),
            goalBB->GetVertices()[i].y - (0.5f * debugGoalDots[i]->GetScaleHeight())
        );
        debugProjDots[i]->SetPosition(
            projBB->GetVertices()[i].x - (0.5f * debugProjDots[i]->GetScaleWidth()),
            projBB->GetVertices()[i].y - (0.5f * debugProjDots[i]->GetScaleHeight())
        );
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

    monsterSprite->SetPosition(x, y);
    if (IsCollidingWithPlatforms(monsterSprite)) {
        x = oldPos.x;
        monsterSprite->SetPosition(x, y);
    }

    // Jump & vertical movement
    if (input->IsKeyPressed("Jump") && !isJumping) {
        float ratio = dt / 16.7f;
        gravity = 0.12f * ratio;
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
    if (input->IsKeyPressed("Attack") && !isProjectileActive) {
        monsterSprite->PlayAnim("attack");
        isProjectileActive = true;
        glm::vec2 mPos = monsterSprite->GetPosition();
        projectileSprite->SetPosition(mPos.x, mPos.y);
    }

    if (isProjectileActive) {
        glm::vec2 pPos = projectileSprite->GetPosition();
        int direction = monsterSprite->IsFlipHorizontal() ? -1 : 1;
        pPos.x += 0.5f * direction * dt;

        float maxX = 1920.0f - projectileSprite->GetScaleWidth();
        if (pPos.x > maxX || pPos.x < 0.0f) {
            isProjectileActive = false;
        }

        projectileSprite->Update(dt);
        projectileSprite->SetPosition(pPos.x, pPos.y);
        projectileSprite->PlayAnim("Idle-1");
    }
    else {
        projectileSprite->SetPosition(-100.0f, -100.0f);
    }

    if (input->IsKeyPressed("Attack")) {
        monsterSprite->PlayAnim("attack");
    }
    if (input->IsKeyReleased("Attack")) {
        projectileSprite->PlayAnim("Idle");
    }

    // Win / death check
    bool hitGoal = monsterSprite->GetBoundingBox()->CollideWith(goalSprite->GetBoundingBox());
    bool fellOut = (y <= 0.0f);

    if (hitGoal || fellOut) {
        ResetLevel();
        if (hitGoal) {
            game->SetScreenState(ScreenState::WIN);
        }
        else {
            deathSound->Play(false);
            game->SetScreenState(ScreenState::DEATH);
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
    backgroundSprite->Draw();
    fpsText->Draw();

    for (Sprite* s : solidPlatforms) {
        s->Draw();
    }

    monsterSprite->Draw();
    projectileSprite->Draw();
    goalSprite->Draw();

    if (debug) {
        for (int i = 0; i < 4; ++i) {
            debugGoalDots[i]->Draw();
            debugProjDots[i]->Draw();
        }
    }
}