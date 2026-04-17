#ifndef POISON_MUSHROOM_HPP
#define POISON_MUSHROOM_HPP

#include "object/entity/Enemy.hpp"

class PoisonMushroom : public Enemy {
public:
    PoisonMushroom(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos)
        : Enemy(drawable, zIndex, fixedPos) {
        m_Direction = 1;
    }

    void Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) override;
};

#endif
