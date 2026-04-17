#ifndef MAPID10BLOCK_HPP
#define MAPID10BLOCK_HPP

#include "object/block/Block.hpp"

class MapId10Block : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 10;
  MapId10Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
