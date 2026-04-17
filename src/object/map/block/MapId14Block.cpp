#include "object/map/block/MapId14Block.hpp"

MapId14Block::MapId14Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : BrickBlock(drawable, 10.0f, fixedPos, BlockType::SOLID) {

}
