#include "object/block/Block.hpp"
#include "core/ResourceIndices.hpp"
#include "manager/ResourceManager.hpp"
#include "object/entity/Player.hpp"
#include "util/CoordinateConverter.hpp"

namespace {
std::vector<BlockSpawnRequest> g_BlockSpawnRequests;
}

Block::Block(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos, BlockType type)
    : Entity(drawable, zIndex, fixedPos), m_Type(type) {
    if (m_Type == BlockType::HIDDEN) {
        m_IsVisible = false;
    }
}

void Block::Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) {
    (void)dt;
    (void)cameraX;
    (void)playerPos;
    (void)entities;
    // Standard block update: typically static
}

void Block::OnCollision(CollidableObject* other, CollisionType type) {
    (void)type;
    
    // If it's a hidden block and not revealed, collision only works from the bottom (OnHit)
    if (m_Type == BlockType::HIDDEN && !m_IsRevealed) {
        // Implementation might depend on the physics manager's broadphase
        // For now, we rely on OnHit being called by the Player's collision logic
    }
    
    if (m_Type == BlockType::DEATH) {
        if (auto player = dynamic_cast<Player*>(other)) {
            player->Kill();
        }
    }
}

void Block::OnHit() {
    if (m_Spent) return;

    if (m_Type == BlockType::HIDDEN) {
        m_IsRevealed = true;
        m_IsVisible = true;
        if (s_ResourceManager && m_GameObject) {
            if (auto revealedSprite = s_ResourceManager->GetImage(1, CAT_BLOCK)) {
                m_GameObject->SetDrawable(revealedSprite);
            }
        }
        m_Spent = true;
    }
}

void Block::QueueSpawnRequest(const BlockSpawnKind kind, const glm::ivec2 fixedPos) {
    g_BlockSpawnRequests.push_back({kind, fixedPos});
}

std::vector<BlockSpawnRequest> Block::ConsumeSpawnRequests() {
    auto pending = g_BlockSpawnRequests;
    g_BlockSpawnRequests.clear();
    return pending;
}

void BrickBlock::OnHit() {
    if (m_Spent) return;
    Block::OnHit();
    if (m_Type == BlockType::BRICK) {
        m_Broken = true;
        m_IsVisible = false;
    }
}

void QuestionBlock::OnHit() {
    if (m_Spent) return;
    Block::OnHit();

    if (m_Content == 2 || m_Content == 7) {
        QueueSpawnRequest(BlockSpawnKind::COIN_POPUP, {m_FixedPos.x + 10, m_FixedPos.y});
    } else if (m_Content == 101) {
        QueueSpawnRequest(BlockSpawnKind::KURI_POPUP, {m_FixedPos.x, m_FixedPos.y});
    }

    if (s_ResourceManager && m_GameObject) {
        if (auto spentSprite = s_ResourceManager->GetImage(3, CAT_BLOCK)) {
            m_GameObject->SetDrawable(spentSprite);
        }
    }

    m_Spent = true;
}

void SwitchBlock::OnHit() {
    Block::OnHit();
    m_State = !m_State;
    // Note: This would typically toggle a global registry of switch-controlled entities
}

PipeBlock::PipeBlock(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos, const bool isTopSegment)
    : Block(drawable, zIndex, fixedPos, BlockType::SOLID), m_IsTopSegment(isTopSegment) {
    m_Size = {6000, 3000};
}

void PipeBlock::Draw(const float cameraX) {
    if (!m_GameObject || !m_IsVisible) {
        return;
    }

    const float wx = static_cast<float>(m_FixedPos.x) / 100.0f + 30.0f;
    const float wy = static_cast<float>(m_FixedPos.y) / 100.0f + 15.0f;
    m_GameObject->m_Transform.translation = Util::CoordinateConverter::MapToPTSD(wx, wy, cameraX);
    m_GameObject->m_Transform.scale = Util::CoordinateConverter::ConvertScale({1.0f, 1.0f});
    m_GameObject->Draw();
}

void PipeBlock::Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) {
    (void)dt;
    (void)cameraX;
    (void)entities;

    if (!m_IsTopSegment || m_HasSpawnedEnemy) {
        return;
    }

    const bool playerWithinX = playerPos.x + 3000 > m_FixedPos.x - 3000 &&
                               playerPos.x < m_FixedPos.x + 9000;
    const bool playerWithinY = playerPos.y > m_FixedPos.y - 12000 &&
                               playerPos.y < m_FixedPos.y + 12000;

    if (playerWithinX && playerWithinY) {
        QueueSpawnRequest(BlockSpawnKind::PIPE_KURI_POPUP, {m_FixedPos.x + 3000, m_FixedPos.y - 3000});
        m_HasSpawnedEnemy = true;
    }
}

ScriptedQuestionBlock::ScriptedQuestionBlock(const std::shared_ptr<Core::Drawable>& drawable, float zIndex, glm::ivec2 fixedPos,
    const ScriptedQuestionBehavior behavior)
    : QuestionBlock(drawable, zIndex, fixedPos, BlockType::QUESTION), m_Behavior(behavior), m_BaseFixedY(fixedPos.y) {
    if (m_Behavior == ScriptedQuestionBehavior::HIDDEN_MULTI_POISON) {
        m_Type = BlockType::HIDDEN;
        m_IsVisible = false;
    }
}

void ScriptedQuestionBlock::Update(float dt, float cameraX, const glm::ivec2& playerPos, const std::vector<std::shared_ptr<Entity>>& entities) {
    QuestionBlock::Update(dt, cameraX, playerPos, entities);

    if (!m_Spent && m_Behavior == ScriptedQuestionBehavior::EVADE_COIN) {
        const bool playerWithinX = playerPos.x + 3200 > m_FixedPos.x - 300 &&
                                   playerPos.x < m_FixedPos.x + 3300;
        const int targetY = playerWithinX ? std::max(m_BaseFixedY - 9000, playerPos.y - 4200) : m_BaseFixedY;
        const int moveStep = static_cast<int>(9000.0f * dt);
        if (m_FixedPos.y < targetY) {
            m_FixedPos.y = std::min(m_FixedPos.y + moveStep, targetY);
        } else if (m_FixedPos.y > targetY) {
            m_FixedPos.y = std::max(m_FixedPos.y - moveStep, targetY);
        }
    }

    if (!m_FactoryActive) {
        return;
    }

    if (m_Behavior != ScriptedQuestionBehavior::HIDDEN_MULTI_POISON && m_RemainingSpawns <= 0) {
        return;
    }

    m_FactoryTimer += dt;
    if (m_FactoryTimer < 0.18f) {
        return;
    }

    m_FactoryTimer = 0.0f;
    if (m_Behavior == ScriptedQuestionBehavior::MULTI_COIN) {
        QueueSpawnRequest(BlockSpawnKind::COIN_POPUP, {m_FixedPos.x + 10, m_FixedPos.y});
    } else if (m_Behavior == ScriptedQuestionBehavior::MULTI_KURI) {
        QueueSpawnRequest(BlockSpawnKind::KURI_POPUP, {m_FixedPos.x, m_FixedPos.y});
    } else if (m_Behavior == ScriptedQuestionBehavior::HIDDEN_MULTI_POISON) {
        QueueSpawnRequest(BlockSpawnKind::POISON_MUSHROOM_POPUP, {m_FixedPos.x, m_FixedPos.y - 3000});
    }
    if (m_Behavior != ScriptedQuestionBehavior::HIDDEN_MULTI_POISON) {
        --m_RemainingSpawns;
    }
}

void ScriptedQuestionBlock::OnHit() {
    if (m_Spent) {
        return;
    }

    switch (m_Behavior) {
    case ScriptedQuestionBehavior::EVADE_COIN:
    case ScriptedQuestionBehavior::COIN:
    case ScriptedQuestionBehavior::APPROX_ITEM:
        QueueSpawnRequest(BlockSpawnKind::COIN_POPUP, {m_FixedPos.x + 10, m_FixedPos.y});
        m_Spent = true;
        break;
    case ScriptedQuestionBehavior::KURI:
    case ScriptedQuestionBehavior::APPROX_BAD_ITEM:
        QueueSpawnRequest(BlockSpawnKind::KURI_POPUP, {m_FixedPos.x, m_FixedPos.y});
        m_Spent = true;
        break;
    case ScriptedQuestionBehavior::MULTI_COIN:
        m_FactoryActive = true;
        m_RemainingSpawns = 20;
        m_Spent = true;
        break;
    case ScriptedQuestionBehavior::MULTI_KURI:
        m_FactoryActive = true;
        m_RemainingSpawns = 6;
        m_Spent = true;
        break;
    case ScriptedQuestionBehavior::HIDDEN_MULTI_POISON:
        m_Type = BlockType::SOLID;
        m_IsVisible = true;
        m_IsRevealed = true;
        m_FactoryActive = true;
        m_RemainingSpawns = 0;
        m_Spent = true;
        if (s_ResourceManager && m_GameObject) {
            if (auto revealedSprite = s_ResourceManager->GetImage(1, CAT_BLOCK)) {
                m_GameObject->SetDrawable(revealedSprite);
            }
        }
        break;
    }

    ApplySpentSprite();
}

void ScriptedQuestionBlock::ApplySpentSprite() {
    if (m_Behavior == ScriptedQuestionBehavior::HIDDEN_MULTI_POISON) {
        return;
    }
    if (s_ResourceManager && m_GameObject) {
        if (auto spentSprite = s_ResourceManager->GetImage(3, CAT_BLOCK)) {
            m_GameObject->SetDrawable(spentSprite);
        }
    }
}
