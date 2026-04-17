#ifndef KURI_HPP
#define KURI_HPP

#include "object/entity/Enemy.hpp"

/**
 * @brief Kuri (atype 3): Standard walking enemy.
 */
class Kuri : public Enemy {
public:
    using Enemy::Enemy;
    void Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) override;
};

#endif
