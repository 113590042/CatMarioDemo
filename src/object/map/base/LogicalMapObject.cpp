#include "object/map/base/LogicalMapObject.hpp"

LogicalMapObject::LogicalMapObject(const glm::ivec2 &fixedPos)
    : Entity(nullptr, 0.0f, fixedPos) {
  m_IsVisible = false;
  m_IsGravityEnabled = false;
}

void LogicalMapObject::Update(float dt, float cameraX, const glm::ivec2 &playerPos,
                              const std::vector<std::shared_ptr<Entity>> &entities) {
  (void)dt;
  (void)cameraX;
  (void)playerPos;
  (void)entities;
}

void LogicalMapObject::Draw(float cameraX) { (void)cameraX; }
