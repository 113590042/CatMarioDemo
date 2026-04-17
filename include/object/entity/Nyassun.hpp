#ifndef NYASSUN_HPP
#define NYASSUN_HPP

#include "object/entity/Enemy.hpp"

/**
 * @brief Nyassun (atype 86): The cat that drops from the ceiling.
 */
class Nyassun : public Enemy {
public:
    using Enemy::Enemy;
    void Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) override;
private:
    bool m_HasDropped = false;
};

#endif
