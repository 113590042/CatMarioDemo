#include "object/entity/Player.hpp"
#include "Core/Context.hpp"
#include "Util/Input.hpp"
#include "core/ResourceIndices.hpp"
#include "object/block/Block.hpp"
#include "object/block/Spring.hpp"
#include "object/entity/Enemy.hpp"
#include "object/hazard/Hazard.hpp"
#include "util/CoordinateConverter.hpp"
#include <cmath>

int Player::m_Lives = 2;
bool Player::s_IsDead = false;

Player::Player() : GameObject(nullptr, 1.0f) {
  m_Transform.translation = {0.0f, 0.0f};
  m_FixedPos = {5600, 32000};
  m_FixedVel = {0, 0};
  s_IsDead = false;
}

void Player::Update(float dt, float cameraX, ResourceManager &resources,
                    SoundManager &sound,
                    const std::vector<std::shared_ptr<Entity>> &entities) {
  if (m_IsDead) {
    m_DeathTimer++;
    m_FixedVel.y += 40;
    if (m_FixedVel.y > 1000) m_FixedVel.y = 1000;
    m_FixedPos.y += static_cast<int>(m_FixedVel.y * (dt / 0.016f));
    UpdateAnimation(resources, false);
    return;
  }

  // Adjusting original 60FPS constants for delta time
  // In Syobon, 1 unit was 1 frame (~16.6ms).
  // We'll scale movement by (dt / 0.0166f) or similar if needed.
  // For now, we utilize the input to change m_FixedVel.

  // --- 1. INPUT -> STATE MAPPING ---
  int actaon0 = 0;
  if (Util::Input::IsKeyPressed(Util::Keycode::LEFT) ||
      Util::Input::IsKeyPressed(Util::Keycode::A)) {
    actaon0 = -1;
    m_Muki = 1;
  } else if (Util::Input::IsKeyPressed(Util::Keycode::RIGHT) ||
             Util::Input::IsKeyPressed(Util::Keycode::D)) {
    actaon0 = 1;
    m_Muki = 0;
  }

  bool jumpInput = Util::Input::IsKeyPressed(Util::Keycode::Z) ||
                   Util::Input::IsKeyPressed(Util::Keycode::SPACE) ||
                   Util::Input::IsKeyPressed(Util::Keycode::UP) ||
                   Util::Input::IsKeyPressed(Util::Keycode::W);

  if (jumpInput) {
    if (m_JumpState == 10)
      m_JumpState = 1;
    else if (m_JumpState == 0)
      m_JumpState = 10;
  } else {
    m_JumpState = 0;
  }

  // --- 2. ACCELERATION & FRICTION ---
  constexpr int ACCEL_VAL = 25;
  constexpr int MAX_X_WALK = 400;
  constexpr int MAX_X_RUN = 600;

  if (actaon0 == -1) {
    if (!(m_IsGrounded == false && m_FixedVel.x < -MAX_X_WALK)) {
      if (m_FixedVel.x > -MAX_X_RUN)
        m_FixedVel.x -= ACCEL_VAL;
    }
    m_Kasok += 1;
  } else if (actaon0 == 1) {
    if (!(m_IsGrounded == false && m_FixedVel.x > MAX_X_WALK)) {
      if (m_FixedVel.x < MAX_X_RUN)
        m_FixedVel.x += ACCEL_VAL;
    }
    m_Kasok += 1;
  } else {
    if (m_Kasok > 0)
      m_Kasok -= 2;
    if (m_Kasok < 0)
      m_Kasok = 0;

    if (m_IsGrounded) {
      constexpr int FRICTION = 60;
      if (m_FixedVel.x > 0) {
        m_FixedVel.x -= FRICTION;
        if (m_FixedVel.x < 0)
          m_FixedVel.x = 0;
      } else if (m_FixedVel.x < 0) {
        m_FixedVel.x += FRICTION;
        if (m_FixedVel.x > 0)
          m_FixedVel.x = 0;
      }
    }
  }

  if (!m_IsGrounded) {
    constexpr int AIR_RESISTANCE = 15;
    if (m_FixedVel.x > 100)
      m_FixedVel.x -= AIR_RESISTANCE;
    else if (m_FixedVel.x < -100)
      m_FixedVel.x += AIR_RESISTANCE;
  }

  if (m_Kasok > 8)
    m_Kasok = 8;

  // --- 3. JUMP & GRAVITY ---
  if (m_JumpTimer >= 0)
    m_JumpTimer--;

  if (m_JumpState == 1 && m_IsGrounded) {
    m_FixedPos.y -= 400;
    m_FixedVel.y = -1000;
    m_JumpTimer = 10;
    m_IsGrounded = false;
    m_JumpState = 0;
    sound.PlaySFX(SFXId::JUMP);
  }

  if (jumpInput && m_JumpTimer == 8 && m_FixedVel.y >= -800) {
    if (m_Kasok < 2)
      m_FixedVel.y = -1100;
    else if (m_Kasok < 6)
      m_FixedVel.y = -1200;
    else
      m_FixedVel.y = -1300;
  }

  // Velocity Integration scaled by frame time
  m_FixedPos.x += static_cast<int>(m_FixedVel.x * (dt / 0.016f));
  m_FixedPos.y += static_cast<int>(m_FixedVel.y * (dt / 0.016f));

  m_FixedVel.y += 40;
  if (m_FixedVel.y > 800)
    m_FixedVel.y = 800;

  m_IsGrounded = false;

  // --- 4. SCREEN BOUNDS ---
  long clampLeft = static_cast<long>(cameraX * 100.0f) + 100;
  if (m_FixedPos.x < clampLeft) {
    m_FixedPos.x = clampLeft;
    m_FixedVel.x = 0;
  }

  // --- 4.4 DEFERRED DEATH CHECK ---
  if (m_HP <= 0 && !m_IsDead) {
      Die(sound);
  }

  // --- 4.5 FALLING DEATH CHECK ---
  if (m_FixedPos.y > 45000) {
      Die(sound);
  }

  // --- 5. COLLISION RESOLUTION ---
  for (const auto &entity : entities) {
    if (!entity) continue;

    // 5.1 Block Collisions
    if (const auto block = std::dynamic_pointer_cast<Block>(entity)) {
        const glm::ivec2 bPos = block->GetFixedPos();
        const glm::ivec2 bSize = block->GetSize();
        const int playerLeft = m_FixedPos.x;
        const int playerRight = m_FixedPos.x + WIDTH;
        const int playerTop = m_FixedPos.y;
        const int playerBottom = m_FixedPos.y + HEIGHT;
        const int blockLeft = bPos.x;
        const int blockRight = bPos.x + bSize.x;
        const int blockTop = bPos.y;
        const int blockBottom = bPos.y + bSize.y;

        if (block->GetType() == BlockType::DEATH) {
          const bool overlapsDeathBlock =
              playerRight > blockLeft + 300 &&
              playerLeft < blockRight - 300 &&
              playerBottom > blockTop + 300 &&
              playerTop < blockBottom - 300;
          if (overlapsDeathBlock) {
            Die(sound);
            continue;
          }
        }

        // TOP COLLISION (Landing on block)
        if (playerRight > blockLeft + 500 && playerLeft < blockRight - 500 &&
            playerBottom > blockTop &&
            playerBottom < blockBottom && m_FixedVel.y >= -100) {

          if (block->IsHidden()) continue;

          m_FixedPos.y = bPos.y - HEIGHT + 100;
          m_FixedVel.y = 0;
          m_IsGrounded = true;

          if (std::dynamic_pointer_cast<Spring>(block)) {
            m_FixedVel.y = -2400;
            m_IsGrounded = false;
          }
        }

        // BOTTOM COLLISION (Hitting head)
        const int overlapLeft = std::max(playerLeft, blockLeft);
        const int overlapRight = std::min(playerRight, blockRight);
        const int overlapWidth = overlapRight - overlapLeft;
        if (overlapWidth > 400 &&
            playerTop > blockTop - 500 &&
            playerTop < blockBottom - 200 &&
            m_FixedVel.y < 0) {

          m_FixedPos.y = bPos.y + bSize.y;
          if (m_FixedVel.y < 0)
            m_FixedVel.y = -m_FixedVel.y * 2 / 3;
          block->OnHit();
          continue;
        }

        // SIDE COLLISION
        if (playerBottom > blockTop + 1300 && playerTop < blockBottom) {
          if (block->IsHidden()) continue;

          if (playerRight > blockLeft && playerLeft < blockLeft + 1000 &&
              m_FixedVel.x >= 0) {
            m_FixedPos.x = bPos.x - WIDTH;
            m_FixedVel.x = 0;
          }
          if (playerRight > blockRight - 2000 &&
              playerLeft < blockRight && m_FixedVel.x <= 0) {
            m_FixedPos.x = bPos.x + bSize.x;
            m_FixedVel.x = 0;
          }
        }
    }
    // 5.2 Enemy & Hazard Collisions
    else {
        const glm::ivec2 ePos = entity->GetFixedPos();
        const int E_WIDTH = 2500;
        const int E_HEIGHT = 2500;

        // Broad AABB check
        if (m_FixedPos.x + WIDTH > ePos.x + 500 && m_FixedPos.x < ePos.x + E_WIDTH - 500 &&
            m_FixedPos.y + HEIGHT > ePos.y + 500 && m_FixedPos.y < ePos.y + E_HEIGHT - 500) {
            
            if (const auto enemy = std::dynamic_pointer_cast<Enemy>(entity)) {
                if (enemy->IsDead()) continue;

                // STOMP CHECK: Falling onto enemy head
                if (m_FixedVel.y > 0 && m_FixedPos.y + HEIGHT < ePos.y + 1500) {
                    enemy->Die();
                    m_FixedVel.y = -1500; // Original bounce
                    sound.PlaySFX(SFXId::HUMI);
                } else {
                    Die(sound);
                }
            } else if (std::dynamic_pointer_cast<Hazard>(entity)) {
                Die(sound);
            }
        }
    }
  }

  if (m_FixedVel.x != 0) {
    m_AnimTimer += std::abs(m_FixedVel.x);
    if (m_AnimTimer >= 2000)
      m_AnimTimer -= 2000;
  } else {
    m_AnimTimer = 0;
  }

  UpdateAnimation(resources, m_IsGrounded);
}

void Player::UpdateAnimation(ResourceManager &resources, bool onGround) {
  int frame = ID_PLAYER_STAND;
  if (!onGround) {
    frame = ID_PLAYER_FRAME3;
  } else if (m_FixedVel.x != 0) {
    frame = (m_AnimTimer < 1000) ? ID_PLAYER_FRAME1 : ID_PLAYER_FRAME2;
  }
  if (const auto sprite = resources.GetImage(frame, CAT_PLAYER)) {
    m_Drawable = sprite;
  }
}

void Player::UpdateTransform(const float cameraX) {
  float wx = static_cast<float>(m_FixedPos.x) / 100.0f + 15.0f;
  float wy = static_cast<float>(m_FixedPos.y) / 100.0f + 18.0f;

  m_Transform.translation = Util::CoordinateConverter::MapToPTSD(wx, wy, cameraX);
  
  glm::vec2 baseScale = Util::CoordinateConverter::ConvertScale({1.0f, 1.0f});
  m_Transform.scale = {(m_Muki == 0) ? baseScale.x : -baseScale.x, baseScale.y};
}

void Player::Draw(float cameraX) {
  UpdateTransform(cameraX);
  GameObject::Draw();
}

void Player::Die(SoundManager &sound) {
    if (m_IsDead) return;
    m_IsDead = true;
    s_IsDead = true;
    m_HP = 0;
    m_FixedVel.y = -1000; // Hop up before falling
    AddDeath();
    sound.PlaySFX(SFXId::DEATH);
}
