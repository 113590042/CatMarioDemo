#include "object/map/block/MapId6Block.hpp"

MapId6Block::MapId6Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : BrickBlock(drawable, 10.0f, fixedPos, BlockType::SOLID) {

}
