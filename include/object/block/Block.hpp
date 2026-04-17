#ifndef BLOCK_HPP
#define BLOCK_HPP

#include "object/Entity.hpp"
#include <memory>
#include <string>
#include <vector>

enum class BlockType {
    BRICK,      // 1, 2, 3
    COIN,       // 9
    QUESTION,   // Item blocks
    SOLID,      // 4, 5, 6
    HIDDEN,     // 7 (Invisible until hit from below)
    DEATH,      // 8 (Kills player on touch)
    SWITCH      // 130 (State toggle)
};

enum class BlockSpawnKind {
    COIN_POPUP,
    KURI_POPUP,
    PIPE_KURI_POPUP,
    POISON_MUSHROOM_POPUP
};

enum class ScriptedQuestionBehavior {
    EVADE_COIN,
    COIN,
    KURI,
    APPROX_ITEM,
    APPROX_BAD_ITEM,
    MULTI_COIN,
    MULTI_KURI,
    HIDDEN_MULTI_POISON
};

struct BlockSpawnRequest {
    BlockSpawnKind kind;
    glm::ivec2 fixedPos;
};

/**
 * @brief Common base for all block objects.
 */
class Block : public Entity {
public:
    Block(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos, BlockType type);
    ~Block() override = default;

    virtual void Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) override;
    
    // Default collision behavior for blocks
    void OnCollision(CollidableObject* other, CollisionType type) override;

    // Hit by player from below
    virtual void OnHit();

    [[nodiscard]] BlockType GetType() const { return m_Type; }
    [[nodiscard]] bool IsHidden() const { return m_Type == BlockType::HIDDEN && !m_IsRevealed; }

    static std::vector<BlockSpawnRequest> ConsumeSpawnRequests();

protected:
    static void QueueSpawnRequest(BlockSpawnKind kind, glm::ivec2 fixedPos);

    BlockType m_Type;
    bool m_IsRevealed = false; // For HIDDEN blocks
    bool m_Spent = false;      // For Question blocks
};

/**
 * @brief BrickBlock: Can be broken or bumped.
 */
class BrickBlock : public Block {
public:
    using Block::Block;
    void OnHit() override;
    bool IsDead() const override { return m_Broken; }

private:
    bool m_Broken = false;
};

/**
 * @brief QuestionBlock: Contains items.
 */
class QuestionBlock : public Block {
public:
    using Block::Block;
    void OnHit() override;
    void SetContent(int contentId) { m_Content = contentId; }
private:
    int m_Content = 0;
};

/**
 * @brief SwitchBlock: ON/OFF or P-Switch.
 */
class SwitchBlock : public Block {
public:
    using Block::Block;
    void OnHit() override;
private:
    bool m_State = false;
};

class PipeBlock : public Block {
public:
    PipeBlock(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos, bool isTopSegment);
    void Draw(float cameraX) override;
    void Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) override;

private:
    bool m_IsTopSegment = false;
    bool m_HasSpawnedEnemy = false;
};

class ScriptedQuestionBlock : public QuestionBlock {
public:
    ScriptedQuestionBlock(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos, ScriptedQuestionBehavior behavior);

    void Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) override;
    void OnHit() override;

private:
    void ApplySpentSprite();

    ScriptedQuestionBehavior m_Behavior;
    int m_BaseFixedY = 0;
    bool m_FactoryActive = false;
    float m_FactoryTimer = 0.0f;
    int m_RemainingSpawns = 0;
};

#endif
