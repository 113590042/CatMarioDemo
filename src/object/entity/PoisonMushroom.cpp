#include "object/entity/PoisonMushroom.hpp"

void PoisonMushroom::Update(float dt, float cameraX, const glm::ivec2& playerPos,
                            const std::vector<std::shared_ptr<Entity>>& entities) {
    (void)dt;
    (void)cameraX;
    (void)playerPos;

    if (m_Grounded) {
        m_FixedVel.x = (m_Direction == 0 ? -120 : 120);
    }

    ResolveCollisions(entities);

    m_FixedPos.x += m_FixedVel.x;
    m_FixedPos.y += m_FixedVel.y;
}
