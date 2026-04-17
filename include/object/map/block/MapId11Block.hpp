#ifndef MAPID11BLOCK_HPP
#define MAPID11BLOCK_HPP

#include "object/block/Block.hpp"

class MapId11Block : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 11;
  MapId11Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
