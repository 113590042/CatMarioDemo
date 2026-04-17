#include "object/entity/Kuri.hpp"

void Kuri::Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) {
    (void)cameraX;
    (void)playerPos;
    (void)dt;

    // 1. Walking physics
    if (m_Grounded) {
        m_FixedVel.x = (m_Direction == 0 ? -150 : 150);
    }

    // 2. Resolve Collisions (Gravity included in base class method)
    ResolveCollisions(entities);

    // 3. Move
    m_FixedPos.x += m_FixedVel.x;
    m_FixedPos.y += m_FixedVel.y;
}
