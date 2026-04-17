#ifndef LOGICAL_MAP_OBJECT_HPP
#define LOGICAL_MAP_OBJECT_HPP

#include "object/Entity.hpp"

class LogicalMapObject : public Entity {
public:
  explicit LogicalMapObject(const glm::ivec2 &fixedPos);

  void Update(float dt, float cameraX, const glm::ivec2 &playerPos,
              const std::vector<std::shared_ptr<Entity>> &entities) override;
  void Draw(float cameraX) override;
};

#endif
