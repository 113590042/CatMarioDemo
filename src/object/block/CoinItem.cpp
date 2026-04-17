#include "object/block/CoinItem.hpp"
#include "object/entity/Player.hpp"

CoinItem::CoinItem(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos)
    : Block(drawable, zIndex, fixedPos, BlockType::COIN) {
    m_IsVisible = true;
}

void CoinItem::Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) {
    (void)dt;
    (void)cameraX;
    (void)playerPos;
    (void)entities;
}

void CoinItem::OnCollision(CollidableObject* other, CollisionType type) {
    (void)type; 
    // Any collision with the player collects the coin
    if (dynamic_cast<Player*>(other) != nullptr) {
        m_IsVisible = false;
        m_Spent = true;
        SetFixedPos({-8000000, -8000000}); // Move far away (original logic)
        // In the future, trigger score and sound here
    }
}

CoinPopupEntity::CoinPopupEntity(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos)
    : Entity(drawable, zIndex, fixedPos) {
    m_FixedVel = {0, -800};
    m_IsGravityEnabled = false;
}

void CoinPopupEntity::Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) {
    (void)cameraX;
    (void)playerPos;
    (void)entities;

    if (m_IsExpired) {
        return;
    }

    m_Lifetime += dt;
    m_FixedPos.y += static_cast<int>(m_FixedVel.y * (dt / 0.016f));
    m_FixedVel.y += 80;

    if (m_Lifetime >= 0.45f) {
        m_IsExpired = true;
        m_IsVisible = false;
        m_FixedPos = {-8000000, -8000000};
    }
}
