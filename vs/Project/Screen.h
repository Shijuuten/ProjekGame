#pragma once

namespace Engine {
    class Game; // Forward declaration

    class Screen {
    public:
        virtual ~Screen() = default;
        virtual void Init(Game* game) = 0;
        virtual void Update(Game* game) = 0;
        virtual void Render(Game* game) = 0;
    };
}