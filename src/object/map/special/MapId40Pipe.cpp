#include "object/map/special/MapId40Pipe.hpp"

MapId40Pipe::MapId40Pipe(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos)
    : BrickBlock(drawable, 10.0f, fixedPos, BlockType::SOLID) {

}
