// BoundingBox.cpp
#include "BoundingBox.h"

using namespace Engine;

bool BoundingBox::CollideWith(const BoundingBox* other) const {
    if (!other) {
        return false;
    }
    return SATCollision::CheckCollision(vertices, other->vertices);
}

void BoundingBox::SetVertices(const glm::vec2& p1, const glm::vec2& p2, const glm::vec2& p3, const glm::vec2& p4) {
    vertices[0] = p1;
    vertices[1] = p2;
    vertices[2] = p3;
    vertices[3] = p4;
}

const RectVertexArray& BoundingBox::GetVertices() const {
    return vertices;
}