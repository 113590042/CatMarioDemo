#ifndef HAZARD_HPP
#define HAZARD_HPP

#include "object/Entity.hpp"
#include <vector>
#include <memory>

enum class HazardType {
    SPIKE,
    FALLING_BLOCK,
    BARRIER
};

/**
 * @brief Base class for environmental hazards and traps.
 */
class Hazard : public Entity {
public:
    Hazard(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos, HazardType type);
    virtual ~Hazard() = default;

    virtual void Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) override;
    void OnCollision(CollidableObject* other, CollisionType type) override;

    HazardType GetHazardType() const { return m_HazardType; }

protected:
    HazardType m_HazardType;
};

class SpikeHazard : public Hazard {
public:
    SpikeHazard(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos);
    void Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) override;
};

#endif
