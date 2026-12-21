// SATCollision.cpp
#include "SATCollision.h"

using namespace Engine;

bool SATCollision::CheckCollision(const RectVertexArray& box1, const RectVertexArray& box2) {
    RectVertexArray normalsBox1 = GetNormals(box1);
    RectVertexArray normalsBox2 = GetNormals(box2);

    // Axes from box 1
    ProjectionResult p1 = GetMinMax(box1, normalsBox1[1]);
    ProjectionResult p2 = GetMinMax(box2, normalsBox1[1]);
    ProjectionResult q1 = GetMinMax(box1, normalsBox1[0]);
    ProjectionResult q2 = GetMinMax(box2, normalsBox1[0]);

    // Axes from box 2
    ProjectionResult r1 = GetMinMax(box1, normalsBox2[1]);
    ProjectionResult r2 = GetMinMax(box2, normalsBox2[1]);
    ProjectionResult s1 = GetMinMax(box1, normalsBox2[0]);
    ProjectionResult s2 = GetMinMax(box2, normalsBox2[0]);

    bool separateP = p1.maxProj < p2.minProj || p2.maxProj < p1.minProj;
    bool separateQ = q1.maxProj < q2.minProj || q2.maxProj < q1.minProj;
    bool separateR = r1.maxProj < r2.minProj || r2.maxProj < r1.minProj;
    bool separateS = s1.maxProj < s2.minProj || s2.maxProj < s1.minProj;

    return !(separateP || separateQ || separateR || separateS);
}

ProjectionResult SATCollision::GetMinMax(const RectVertexArray& box, const glm::vec2& axis) {
    ProjectionResult res;
    res.minProj = DotProduct(box[0], axis);
    res.maxProj = res.minProj;
    res.minIndex = 0;
    res.maxIndex = 0;

    for (size_t i = 1; i < box.size(); ++i) {
        float currProj = DotProduct(box[i], axis);
        if (currProj < res.minProj) {
            res.minProj = currProj;
            res.minIndex = static_cast<int>(i);
        }
        if (currProj > res.maxProj) {
            res.maxProj = currProj;
            res.maxIndex = static_cast<int>(i);
        }
    }

    return res;
}

RectVertexArray SATCollision::GetNormals(const RectVertexArray& corners) {
    RectVertexArray normals;
    for (size_t i = 0; i < corners.size() - 1; ++i) {
        normals[i] = GetNormal(corners[i + 1] - corners[i]);
    }
    normals[corners.size() - 1] = GetNormal(corners[0] - corners[corners.size() - 1]);
    return normals;
}

glm::vec2 SATCollision::GetNormal(const glm::vec2& v) {
    return glm::vec2(-v.y, v.x);
}

float SATCollision::DotProduct(const glm::vec2& a, const glm::vec2& b) {
    return (a.x * b.x) + (a.y * b.y);
}