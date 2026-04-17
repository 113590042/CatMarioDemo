#include "object/map/block/MapId5Block.hpp"

MapId5Block::MapId5Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : BrickBlock(drawable, 10.0f, fixedPos, BlockType::SOLID) {

}
