#ifndef COIN_ITEM_HPP
#define COIN_ITEM_HPP

#include "object/block/Block.hpp"

/**
 * @brief CoinItem: A collectible item that disappears when touched.
 * Corresponds to original ttype 800 or 9.
 */
class CoinItem : public Block {
public:
    CoinItem(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos);
    void Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) override;
    virtual ~CoinItem() = default;

    void OnCollision(CollidableObject* other, CollisionType type) override;
};

class CoinPopupEntity : public Entity {
public:
    CoinPopupEntity(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos);
    void Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) override;
    bool IsDead() const override { return m_IsExpired; }

private:
    bool m_IsExpired = false;
    float m_Lifetime = 0.0f;
};

#endif
