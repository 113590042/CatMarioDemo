#include "object/map/block/MapId8DeathBlock.hpp"

MapId8DeathBlock::MapId8DeathBlock(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : BrickBlock(drawable, 10.0f, fixedPos, BlockType::DEATH) {

}
