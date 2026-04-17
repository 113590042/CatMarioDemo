#include "object/entity/Enemy.hpp"
#include "object/block/Block.hpp"
#include "object/block/Spring.hpp"
#include <vector>

Enemy::Enemy(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos)
    : Entity(drawable, zIndex, fixedPos) {}

void Enemy::OnCollision(CollidableObject* other, CollisionType type) {
    (void)other;
    // Default enemy collision logic: bounce off walls
    if (type == CollisionType::LEFT || type == CollisionType::RIGHT) {
        m_Direction = (m_Direction == 0 ? 1 : 0);
        m_FixedVel.x = -m_FixedVel.x;
    }
}

void Enemy::ResolveCollisions(const std::vector<std::shared_ptr<Entity>>& entities) {
    // 1. Apply Gravity
    if (m_IsGravityEnabled) {
        m_FixedVel.y += 40;
        if (m_FixedVel.y > 1000) m_FixedVel.y = 1000;
    }

    m_Grounded = false;

    // 2. Resolve Environment (Block) Collisions
    for (const auto& entity : entities) {
        auto block = std::dynamic_pointer_cast<Block>(entity);
        if (!block || block->IsHidden()) continue;

        const glm::ivec2 bPos = block->GetFixedPos();
        const glm::ivec2 bSize = block->GetSize();
        const int E_WIDTH = 2800;  // Standard enemy width
        const int E_HEIGHT = 2800; // Standard enemy height

        // TOP COLLISION (Landing on block)
        if (m_FixedPos.x + E_WIDTH > bPos.x + 500 && m_FixedPos.x < bPos.x + bSize.x - 500 &&
            m_FixedPos.y + E_HEIGHT > bPos.y && m_FixedPos.y + E_HEIGHT < bPos.y + bSize.y && m_FixedVel.y >= 0) {
            
            m_FixedPos.y = bPos.y - E_HEIGHT + 100;
            m_FixedVel.y = 0;
            m_Grounded = true;

            // Spring Interaction
            if (std::dynamic_pointer_cast<Spring>(block)) {
                m_FixedVel.y = -1800; // High bounce
                m_Grounded = false;
            }
        }

        // SIDE COLLISION (Wall Bounce)
        if (m_FixedPos.y + E_HEIGHT > bPos.y + 500 && m_FixedPos.y < bPos.y + bSize.y - 500) {
            // Left Wall
            if (m_FixedPos.x + E_WIDTH > bPos.x && m_FixedPos.x < bPos.x + 1000 && m_FixedVel.x > 0) {
                m_FixedPos.x = bPos.x - E_WIDTH;
                m_FixedVel.x = -m_FixedVel.x;
                m_Direction = 1;
            }
            // Right Wall
            else if (m_FixedPos.x < bPos.x + bSize.x && m_FixedPos.x + E_WIDTH > bPos.x + bSize.x - 1000 && m_FixedVel.x < 0) {
                m_FixedPos.x = bPos.x + bSize.x;
                m_FixedVel.x = -m_FixedVel.x;
                m_Direction = 0;
            }
        }
    }
}
