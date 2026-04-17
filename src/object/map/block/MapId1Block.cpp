#include "object/map/block/MapId1Block.hpp"

MapId1Block::MapId1Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : BrickBlock(drawable, 10.0f, fixedPos, BlockType::BRICK) {

}
