#ifndef ENEMY_HPP
#define ENEMY_HPP

#include "object/Entity.hpp"
#include <memory>
#include <vector>
#include <glm/vec2.hpp>

/**
 * @brief Common base for all enemy entities.
 */
class Enemy : public Entity {
public:
    Enemy(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos);
    virtual ~Enemy() = default;

    virtual void Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) override = 0;
    
    // Resolves collisions against the environment (blocks)
    void ResolveCollisions(const std::vector<std::shared_ptr<Entity>>& entities);

    // Default collision behavior for enemies (against Player or other entities)
    void OnCollision(CollidableObject* other, CollisionType type) override;

    void Die() override { m_IsDead = true; }
    bool IsDead() const override { return m_IsDead; }

protected:
    int m_Direction = 0; // 0: Left, 1: Right
    bool m_Grounded = false;
    bool m_IsDead = false;
    bool m_IsGravityEnabled = true;
};

#endif
