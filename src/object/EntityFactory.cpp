#include "object/EntityFactory.hpp"
#include "object/block/Block.hpp"
#include "object/block/Spring.hpp"
#include "object/block/CoinItem.hpp"
#include "object/entity/Enemy.hpp"
#include "object/entity/Kuri.hpp"
#include "object/entity/Morarer.hpp"
#include "object/entity/Nyassun.hpp"
#include "object/hazard/FallingBlock.hpp"
#include "core/ResourceIndices.hpp"

std::shared_ptr<Entity> EntityFactory::Create(const uint8_t id, glm::ivec2 fixedPos, ResourceManager& resources) {
    if (id == 0) return nullptr;

    // Map Mapping Logic based on Original Syobon Action

    if (id == 10) {
        auto drawable = resources.GetImage(ID_BLOCK_10, CAT_BLOCK);
        if (!drawable) return nullptr;
        return std::make_shared<SpikeHazard>(drawable, 15.0f, fixedPos);
    }
    
    // --- Blocks & Tiles ---
    // Ground tiles (5, 6), Question (2, 3), Hidden (7), Death (8), Coin (9), Pipes (40, 41), Switch (130)
    if ((id >= 1 && id <= 9) || id == 40 || id == 41 || id == 130 || id == 131) {
        
        // Ground tiles use CAT_MISC
        if (id == 5 || id == 6) {
            auto drawable = resources.GetImage(id, CAT_MISC);
            if (!drawable) return nullptr;
            return std::make_shared<BrickBlock>(drawable, 10.0f, fixedPos, BlockType::SOLID);
        }

        // Switch blocks
        if (id == 130 || id == 131) {
            auto drawable = resources.GetImage(id, CAT_BLOCK);
            return std::make_shared<SwitchBlock>(drawable, 10.0f, fixedPos, BlockType::SWITCH);
        }

        // Question/Item Blocks (2 and 3 are both item-bearing in original)
        if (id == 2 || id == 3 || id == 7) { // 7 is hidden, but can be treated as Question for logic
            std::shared_ptr<Core::Drawable> drawable = nullptr;
            if (id != 7) {
                drawable = resources.GetImage(id, CAT_BLOCK);
            }
            auto qBlock = std::make_shared<QuestionBlock>(drawable, 10.0f, fixedPos, 
                (id == 7) ? BlockType::HIDDEN : BlockType::QUESTION);
            qBlock->SetContent(id);
            return qBlock;
        }

        // Regular blocks (Pipes, Bricks)
        if (id == 40 || id == 41) {
            auto pipeDrawable = resources.GetImage(id == 40 ? ID_BLOCK_40 : ID_BLOCK_41, CAT_BLOCK);
            if (!pipeDrawable) return nullptr;
            return std::make_shared<PipeBlock>(pipeDrawable, 10.0f, fixedPos, id == 40);
        }

        auto drawable = resources.GetImage(id, CAT_BLOCK);
        if (!drawable) return nullptr;

        auto type = (id == 1) ? BlockType::BRICK : BlockType::SOLID;
        if (id == 8) type = BlockType::DEATH;
        else if (id == 9) type = BlockType::COIN;

        return std::make_shared<BrickBlock>(drawable, 10.0f, fixedPos, type);
    }

    // --- Enemies & Interactive Entities ---
    // Note: In Syobon, some enemies are ID 30 (Morarer) and 86 (Nyassun)
    if (id == 30) {
        auto drawable = resources.GetImage(ID_ENEMY_30, CAT_ENEMY);
        return std::make_shared<Morarer>(drawable, 30.0f, fixedPos);
    }
    
    if (id == 86) {
        auto drawable = resources.GetImage(ID_ENEMY_86, CAT_ENEMY);
        return std::make_shared<Nyassun>(drawable, 30.0f, fixedPos);
    }

    // --- Specials & Springs ---
    if (id == 120) {
        auto drawable = resources.GetImage(16, CAT_BLOCK); // Spring uses block graphic 16
        return std::make_shared<Spring>(drawable, 10.0f, fixedPos);
    }

    // --- Hazards (stype equivalents) ---
    // Original stype 51: Falling block trap
    if (id == 151) { // 151 used as a custom mapping for falling trap block
        auto drawable = resources.GetImage(1, CAT_BLOCK); // Typically looks like a brick
        return std::make_shared<FallingBlock>(drawable, 15.0f, fixedPos, glm::ivec2(3000, 3000));
    }

    // --- Background / Decorative Entities (Non-Collidable) ---
    if (id >= 80 && id <= 83) {
        int resId = ID_BG_2;
        if (id == 80) resId = ID_BG_3;
        if (id == 81) resId = ID_BG_1;
        if (id == 82) resId = ID_BG_2;
        if (id == 83) resId = ID_BG_4;
        auto drawable = resources.GetImage(resId, CAT_BACKGROUND);
        if (!drawable) return nullptr;

        const float zIndex = (id == 81) ? 12.0f : -10.0f;
        return std::make_shared<DecorativeEntity>(drawable, zIndex, fixedPos);
    }

    // Enemy seeds from map data.
    // In the current LEVEL1_1 source, these IDs should spawn immediate enemies.
    if (id >= 50 && id <= 79) {
        auto drawable = resources.GetImage(ID_ENEMY_0, CAT_ENEMY);
        if (!drawable) return nullptr;
        return std::make_shared<Kuri>(drawable, 30.0f, fixedPos);
    }

    return nullptr;
}
