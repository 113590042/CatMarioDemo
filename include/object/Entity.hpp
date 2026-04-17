#ifndef ENTITY_HPP
#define ENTITY_HPP

#include "object/Core/CollidableObject.hpp"
#include "Util/GameObject.hpp"
#include "Core/Context.hpp"
#include "Core/Drawable.hpp"
#include <glm/glm.hpp>
#include <glm/vec2.hpp>
#include <memory>
#include <vector>

class ResourceManager;

/**
 * @brief Base class for all game entities/objects.
 */
class Entity : public CollidableObject {
public:
    Entity(std::shared_ptr<Core::Drawable> drawable, float zIndex, glm::ivec2 fixedPos);
    virtual ~Entity() = default;

    virtual void Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) = 0;
    virtual void Draw(float cameraX);

    // Provide default empty implementation for collision in Entity
    virtual void OnCollision(CollidableObject* other, CollisionType type) override {}

    virtual void Die() {}
    virtual bool IsDead() const { return false; }

    static void SetResourceManager(ResourceManager* resources);

protected:
    static ResourceManager* s_ResourceManager;
    bool m_Grounded = false;
    bool m_IsDead = false;
    bool m_IsLaughing = false;
    bool m_IsGravityEnabled = true;

    std::shared_ptr<Util::GameObject> m_GameObject;
    bool m_IsVisible = true;
};

/**
 * @brief Simple entity for background/decorative objects with no logic.
 */
class DecorativeEntity : public Entity {
public:
    using Entity::Entity;
    void Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) override {
        (void)dt;
        (void)cameraX;
        (void)playerPos;
        (void)entities;
    }
};

#endif
