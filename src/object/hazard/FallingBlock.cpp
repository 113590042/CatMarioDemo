#include "object/hazard/FallingBlock.hpp"
#include <cmath>

FallingBlock::FallingBlock(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos, glm::ivec2 size)
    : Hazard(drawable, zIndex, fixedPos, HazardType::FALLING_BLOCK) {
    SetSize(size);
    m_IsGravityEnabled = false; // We handle gravity manually when triggered
}

void FallingBlock::Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) {
    (void)cameraX;
    (void)entities;

    if (!m_IsTriggered) {
        // Trigger condition: Player is within X-range and slightly below or near
        // Based on original syobon main.cpp L2420-2430 logic
        bool withinX = (playerPos.x + 3000 > m_FixedPos.x + 1000) && 
                       (playerPos.x < m_FixedPos.x + 3000 - 1000);
        bool withinY = (playerPos.y > m_FixedPos.y - 12000) && 
                       (playerPos.y < m_FixedPos.y + 12000); 

        if (withinX && withinY) {
            m_IsTriggered = true;
        }
    }

    if (m_IsTriggered) {
        const float frameScale = dt / 0.016f;

        // Use the same frame-based fixed-point feel as the player so traps
        // don't look like they're moving in slow motion.
        m_FallVelocity += m_AccelerationPerFrame * frameScale;
        if (m_FallVelocity > m_MaxVelocityPerFrame) {
            m_FallVelocity = m_MaxVelocityPerFrame;
        }

        m_FixedPos.y += static_cast<int>(m_FallVelocity * frameScale);
    }
}

void FallingBlock::OnCollision(CollidableObject* other, CollisionType type) {
    (void)type;
    (void)other;
    // Hazard collision kills the player (handled in Player collision logic usually)
}
