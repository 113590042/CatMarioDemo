#ifndef MAPID1BLOCK_HPP
#define MAPID1BLOCK_HPP

#include "object/block/Block.hpp"

class MapId1Block : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 1;
  MapId1Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
