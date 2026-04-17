#include "object/map/block/MapId10Block.hpp"

MapId10Block::MapId10Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : BrickBlock(drawable, 10.0f, fixedPos, BlockType::SOLID) {

}
