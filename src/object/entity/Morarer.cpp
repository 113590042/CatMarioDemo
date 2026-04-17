#include "object/entity/Morarer.hpp"
#include <cmath>

void Morarer::Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) {
    (void)cameraX;
    (void)dt;

    // 1. Morarer AI: Jumps when player is close
    int dx = playerPos.x - m_FixedPos.x;
    int absDx = (dx > 0) ? dx : -dx;
    
    if (m_Grounded) {
        m_FixedVel.x = (m_Direction == 0 ? -120 : 120);
        if (absDx < 15000 && m_JumpTimer <= 0) { // Proximity trigger
            m_FixedVel.y = -1200; // Jump (Original scale)
            m_Grounded = false;
            m_JumpTimer = 60; // Activation cooldown
        }
    }

    if (m_JumpTimer > 0) m_JumpTimer--;

    // 2. Resolve Collisions (Gravity included in base class method)
    ResolveCollisions(entities);

    // 3. Move
    m_FixedPos.x += m_FixedVel.x;
    m_FixedPos.y += m_FixedVel.y;
}
