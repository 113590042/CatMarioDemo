#ifndef MORARER_HPP
#define MORARER_HPP

#include "object/entity/Enemy.hpp"

/**
 * @brief Morarer (atype 30): Reacts to player distance by jumping.
 */
class Morarer : public Enemy {
public:
    using Enemy::Enemy;
    void Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) override;
private:
    int m_JumpTimer = 0;
};

#endif
