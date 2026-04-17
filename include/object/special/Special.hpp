#ifndef SPECIAL_OBJECT_HPP
#define SPECIAL_OBJECT_HPP

#include "object/Core/CollidableObject.hpp"
#include "Util/GameObject.hpp"
#include <memory>
#include <vector>

/**
 * @brief MovingPlatform (srsp types): Horizontal, Vertical, or Path-based platforms.
 */
class MovingPlatform : public CollidableObject {
public:
    MovingPlatform(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos, int movementType);
    virtual ~MovingPlatform() = default;

    void Update(float dt, float cameraX) override;
    void Draw(float cameraX);
    
    void OnCollision(CollidableObject* other, CollisionType type) override;

private:
    int m_MovementType = 0; // mapping srsp/sracttype
    float m_Timer = 0.0f;
    glm::ivec2 m_StartPos;
};

/**
 * @brief FallingBlock (stype 51, 52): Blocks that fall when triggered by player weight.
 */
class FallingBlock : public CollidableObject {
public:
    FallingBlock(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos, int fallDelay);
    virtual ~FallingBlock() = default;

    void Update(float dt, float cameraX) override;
    void OnCollision(CollidableObject* other, CollisionType type) override;

private:
    bool m_IsTriggered = false;
    float m_FallTimer = 0.0f;
    float m_FallDelay = 0.0f;
};

#endif
