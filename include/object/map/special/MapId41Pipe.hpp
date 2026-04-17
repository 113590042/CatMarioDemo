#ifndef MAPID41PIPE_HPP
#define MAPID41PIPE_HPP

#include "object/block/Block.hpp"

class MapId41Pipe : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 41;
  MapId41Pipe(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
