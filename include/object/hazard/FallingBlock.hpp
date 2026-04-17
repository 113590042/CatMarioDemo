#ifndef FALLING_BLOCK_HPP
#define FALLING_BLOCK_HPP

#include "object/hazard/Hazard.hpp"

/**
 * @brief FallingBlock: A trap that falls when the player gets close.
 * Corresponds to original stype 51.
 */
class FallingBlock : public Hazard {
public:
    FallingBlock(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos, glm::ivec2 size);
    virtual ~FallingBlock() = default;

    void Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) override;
    void OnCollision(CollidableObject* other, CollisionType type) override;

private:
    bool m_IsTriggered = false;
    float m_FallVelocity = 0.0f;
    const float m_AccelerationPerFrame = 260.0f;
    const float m_MaxVelocityPerFrame = 3600.0f;
};

#endif
