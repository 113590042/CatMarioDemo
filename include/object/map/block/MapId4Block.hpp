#ifndef MAPID4BLOCK_HPP
#define MAPID4BLOCK_HPP

#include "object/block/Block.hpp"

class MapId4Block : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 4;
  MapId4Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
