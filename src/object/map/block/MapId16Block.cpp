#include "object/map/block/MapId16Block.hpp"

MapId16Block::MapId16Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : BrickBlock(drawable, 10.0f, fixedPos, BlockType::SOLID) {

}
