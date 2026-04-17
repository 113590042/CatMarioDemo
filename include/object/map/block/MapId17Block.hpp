#ifndef MAPID17BLOCK_HPP
#define MAPID17BLOCK_HPP

#include "object/block/Block.hpp"

class MapId17Block : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 17;
  MapId17Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
