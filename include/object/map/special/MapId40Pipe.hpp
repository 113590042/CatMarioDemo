#ifndef MAPID40PIPE_HPP
#define MAPID40PIPE_HPP

#include "object/block/Block.hpp"

class MapId40Pipe : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 40;
  MapId40Pipe(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
