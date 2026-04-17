#include "object/map/special/MapId41Pipe.hpp"

MapId41Pipe::MapId41Pipe(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : BrickBlock(drawable, 10.0f, fixedPos, BlockType::SOLID) {

}
