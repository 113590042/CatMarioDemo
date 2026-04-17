#ifndef PHYSICS_OBJECT_HPP
#define PHYSICS_OBJECT_HPP

#include <glm/vec2.hpp>

/**
 * @brief Base class for objects with physics properties.
 * Uses 100x fixed-point internally for position to match original logic.
 */
class PhysicsObject {
public:
    virtual ~PhysicsObject() = default;
    
    virtual void UpdatePhysics(float dt) {
        (void)dt;
        if (m_IsGravityEnabled) {
            m_FixedVel.y += 40; // Default gravity per step in fixed point
        }
        m_FixedPos += m_FixedVel;
    }

    glm::ivec2 GetFixedPos() const { return m_FixedPos; }
    void SetFixedPos(glm::ivec2 pos) { m_FixedPos = pos; }
    
    glm::ivec2 GetFixedVel() const { return m_FixedVel; }
    void SetFixedVel(glm::ivec2 vel) { m_FixedVel = vel; }

protected:
    glm::ivec2 m_FixedPos = {0, 0}; // 100x fixed point
    glm::ivec2 m_FixedVel = {0, 0}; // 100x fixed point
    bool m_IsGravityEnabled = true;
};

#endif
