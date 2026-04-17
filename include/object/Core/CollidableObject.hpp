#ifndef COLLIDABLE_OBJECT_HPP
#define COLLIDABLE_OBJECT_HPP

#include "object/Core/PhysicsObject.hpp"
#include <glm/vec2.hpp>

enum class CollisionType {
    NONE,
    TOP,
    BOTTOM,
    LEFT,
    RIGHT
};

/**
 * @brief Base class for objects that can collide with each other.
 */
class CollidableObject : public PhysicsObject {
public:
    ~CollidableObject() override = default;

    virtual void OnCollision(CollidableObject* other, CollisionType type) = 0;
    
    [[nodiscard]] glm::ivec2 GetSize() const { return m_Size; }
    void SetSize(const glm::ivec2 size) { m_Size = size; }

    bool CheckCollision(const CollidableObject* other) const {
        return (m_FixedPos.x < other->m_FixedPos.x + other->m_Size.x &&
                m_FixedPos.x + m_Size.x > other->m_FixedPos.x &&
                m_FixedPos.y < other->m_FixedPos.y + other->m_Size.y &&
                m_FixedPos.y + m_Size.y > other->m_FixedPos.y);
    }

protected:
    glm::ivec2 m_Size = {3000, 3000}; // Default tile size 30x30 in 100x fixed point
};

#endif
