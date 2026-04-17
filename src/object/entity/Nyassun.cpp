#include "object/entity/Nyassun.hpp"
#include <cmath>

void Nyassun::Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) {
    (void)cameraX;
    (void)dt;

    // 1. Nyassun logic: Ceiling drop behavior
    if (!m_HasDropped) {
        m_IsGravityEnabled = false;
        int dx = playerPos.x - m_FixedPos.x;
        int absDx = (dx > 0) ? dx : -dx;
        
        if (absDx < 4000) { // Triggered when player is roughly beneath
            m_HasDropped = true;
            m_IsGravityEnabled = true;
            m_FixedVel.y = 200; // Initial nudge down
        }
    }

    // 2. Resolve Collisions (Gravity included in base class method if enabled)
    if (m_HasDropped) {
        ResolveCollisions(entities);
    }

    // 3. Move
    m_FixedPos.x += m_FixedVel.x;
    m_FixedPos.y += m_FixedVel.y;
}
