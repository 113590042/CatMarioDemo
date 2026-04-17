#include "object/hazard/Hazard.hpp"
#include "object/entity/Player.hpp"

Hazard::Hazard(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos, HazardType type)
    : Entity(drawable, zIndex, fixedPos), m_HazardType(type) {}

void Hazard::Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) {
    (void)cameraX;
    (void)playerPos;
    (void)entities;
    // Default physics for simple hazards
    UpdatePhysics(dt);
}

void Hazard::OnCollision(CollidableObject* other, const CollisionType type) {
    (void)type;
    if (auto* player = dynamic_cast<Player*>(other)) {
        player->Kill();
    }
}

SpikeHazard::SpikeHazard(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos)
    : Hazard(drawable, zIndex, fixedPos, HazardType::SPIKE) {
    m_IsGravityEnabled = false;
}

void SpikeHazard::Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) {
    (void)dt;
    (void)cameraX;
    (void)playerPos;
    (void)entities;
}
