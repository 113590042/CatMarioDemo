#ifndef SPRING_HPP
#define SPRING_HPP

#include "object/block/Block.hpp"

/**
 * @brief Spring: A block that propels the player high into the air.
 * Corresponds to original ttype 120.
 */
class Spring : public Block {
public:
    Spring(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos);
    void Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) override;
    virtual ~Spring() = default;

    void OnCollision(CollidableObject* other, CollisionType type) override;
};

#endif
