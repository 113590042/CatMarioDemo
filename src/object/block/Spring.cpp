#include "object/block/Spring.hpp"
#include "object/entity/Player.hpp"

Spring::Spring(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos)
    : Block(drawable, zIndex, fixedPos, BlockType::SOLID) {}

void Spring::Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) {
    (void)dt;
    (void)cameraX;
    (void)playerPos;
    (void)entities;
}

void Spring::OnCollision(CollidableObject* other, CollisionType type) {
    // If player lands on top of the spring
    if (type == CollisionType::TOP) {
        if (auto player = dynamic_cast<Player*>(other)) {
            // Apply a powerful upward boost (md = -2400 in original)
            player->SetFixedVel({player->GetFixedVel().x, -2400}); 
        }
    }
}
