#ifndef MAPID18BLOCK_HPP
#define MAPID18BLOCK_HPP

#include "object/block/Block.hpp"

class MapId18Block : public BrickBlock {
public:
  static constexpr unsigned char kMapId = 18;
  MapId18Block(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
