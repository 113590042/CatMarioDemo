#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "Util/GameObject.hpp"
#include "manager/ResourceManager.hpp"
#include "manager/SoundManager.hpp"
#include "object/Entity.hpp"
#include <memory>
#include <vector>

class Player : public Util::GameObject {
public:
    explicit Player();

    void Update(float dt, float cameraX, ResourceManager& resources, SoundManager& sound, const std::vector<std::shared_ptr<Entity>>& entities);
    void Draw(float cameraX);

    // 100x fixed-point position and velocity
    [[nodiscard]] glm::ivec2 GetFixedPos() const { return m_FixedPos; }
    [[nodiscard]] int GetWidth() const { return WIDTH; }
    [[nodiscard]] int GetHeight() const { return HEIGHT; }
    void SetFixedPos(glm::ivec2 pos) { m_FixedPos = pos; }

    [[nodiscard]] glm::ivec2 GetFixedVel() const { return m_FixedVel; }
    void SetFixedVel(glm::ivec2 vel) { m_FixedVel = vel; }

    void Die(SoundManager& sound);
    void Kill() { m_HP = 0; }
    [[nodiscard]] bool IsDead() const { return m_IsDead; }
    [[nodiscard]] int GetHP() const { return m_HP; }

    static bool IsDeadStatic() { return s_IsDead; }
    static void ResetSceneState() { s_IsDead = false; }

    static int GetLives() { return m_Lives; }
    static void SetLives(int lives) { m_Lives = lives; }
    static void AddDeath() { m_Lives--; } // Negative lives welcomed!

private:
    void UpdateAnimation(ResourceManager& resources, bool onGround);
    void UpdateTransform(float cameraX);

    // Original Syobon Variables (ma, mb, mc, md)
    glm::ivec2 m_FixedPos = {0, 0};
    glm::ivec2 m_FixedVel = {0, 0};
    
    // Animation/State Flags
    int m_AnimTimer = 0;         // mactp
    int m_Muki = 0;              // mmuki (0: Right, 1: Left)
    bool m_IsGrounded = false;   // mzimen
    bool m_IsIce = false;        // mrzimen
    bool m_IsDead = false;       // mhp <= 0
    int m_HP = 1;                // mhp
    int m_DeathTimer = 0;        // mtm (when mtype == 200)

    static int m_Lives;          // Global deaths counter
    int m_JumpTimer = 0;         // mjumptm
    int m_JumpState = 0;         // actaon[1]
    int m_Kasok = 0;             // mkasok (Acceleration Counter)

    static bool s_IsDead;

    // Original sizing (mnobia, mnobib)
    const int WIDTH = 3000;      // mnobia
    const int HEIGHT = 3600;     // mnobib
};

#endif
