// SATCollision.h
#pragma once

#include <GLM/glm.hpp>
#include <array>

namespace Engine {
    using RectVertexArray = std::array<glm::vec2, 4>;

    struct ProjectionResult {
        float minProj = 0.0f;
        float maxProj = 0.0f;
        int minIndex = 0;
        int maxIndex = 0;
    };

    class SATCollision {
    public:
        static bool CheckCollision(const RectVertexArray& box1, const RectVertexArray& box2);

    private:
        static ProjectionResult GetMinMax(const RectVertexArray& box, const glm::vec2& axis);
        static RectVertexArray GetNormals(const RectVertexArray& corners);
        static glm::vec2 GetNormal(const glm::vec2& v);
        static float DotProduct(const glm::vec2& a, const glm::vec2& b);
    };
}