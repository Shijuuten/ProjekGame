// BoundingBox.h
#pragma once

#include "SATCollision.h"
#include <GLM/glm.hpp>

namespace Engine {
    class BoundingBox {
    public:
        bool CollideWith(const BoundingBox* other) const;
        void SetVertices(const glm::vec2& p1, const glm::vec2& p2, const glm::vec2& p3, const glm::vec2& p4);
        const RectVertexArray& GetVertices() const;

    private:
        RectVertexArray vertices{};
    };
}